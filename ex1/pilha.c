#include <stdio.h>
#include <stdlib.h>
#define MAX 10   /* ALTERADO: era 100, o enunciado fixa 10 elementos */
#include "pilha.h"

struct Pilha {
    int dados[MAX];
    int peek;
};

Pilha* criar_pilha(void) {

    Pilha *pilha = (Pilha *) malloc(sizeof(Pilha));

    if (pilha == NULL) {
        return NULL;
    }

    pilha->peek = -1;

    return pilha;
}

void destruir_pilha(Pilha **pilha) {

    if (pilha != NULL && *pilha != NULL) {
        free(*pilha);

        *pilha = NULL;
    }
}

int empty_pilha(const Pilha *pilha) {

    return pilha == NULL || pilha->peek == -1;
}

int full_pilha(const Pilha *pilha) {

    if (pilha == NULL) {
        return 0;
    }

    return pilha->peek == MAX - 1;
}

int peek_pilha(const Pilha *pilha, int *valor) {

    if (pilha == NULL || empty_pilha(pilha) || valor == NULL) {
        return 0;
    }

    *valor = pilha->dados[pilha->peek];

    return 1;
}

/* ALTERADO: adicionadas as quebras de linha (\n) */
void imprimir_pilha(const Pilha *pilha) {

    if (pilha == NULL || empty_pilha(pilha)) {
        printf("Pilha vazia\n");
        return;
    }

    printf("----- Pilha (topo -> base) -----\n");

    for (int i = pilha->peek; i >= 0; i--) {
        printf("|%d|\n", pilha->dados[i]);
    }

    printf("--------------------------------\n");
}

int tamanho_pilha(const Pilha *pilha) {

    if (pilha == NULL) {
        return 0;
    }

    return pilha->peek + 1;
}

/* NOVO: expoe o MAX, ja que a struct e opaca */
int capacidade_pilha(const Pilha *pilha) {

    if (pilha == NULL) {
        return 0;
    }

    return MAX;
}

int pop_pilha(Pilha *pilha, int *valor) {

    if (pilha == NULL || empty_pilha(pilha) || valor == NULL) {
        return 0;
    }

    *valor = pilha->dados[pilha->peek];

    pilha->peek--;

    return 1;
}

int push_pilha(Pilha *pilha, int valor) {

    if (pilha == NULL || full_pilha(pilha)) {
        return 0;
    }

    pilha->peek++;

    pilha->dados[pilha->peek] = valor;

    return 1;
}

/* NOVO: transfere todos os elementos de origem para destino,
 * preservando a ordem, usando uma pilha auxiliar. */
int transferirPilha(Pilha *origem, Pilha *destino) {

    int valor;

    /* 1) Validacoes (nada e alterado se falhar aqui) */
    if (origem == NULL || destino == NULL || origem == destino) {
        return 0;
    }

    /* 2) Verifica a capacidade ANTES de mexer em qualquer pilha */
    int livre = capacidade_pilha(destino) - tamanho_pilha(destino);

    if (tamanho_pilha(origem) > livre) {
        return 0;
    }

    /* 3) Cria a auxiliar; se falhar, ainda nao alteramos nada */
    Pilha *aux = criar_pilha();

    if (aux == NULL) {
        return -1;
    }

    /* 4) origem -> aux (inverte a ordem) */
    while (pop_pilha(origem, &valor)) {
        push_pilha(aux, valor);
    }

    /* 5) aux -> destino (inverte de novo: ordem original restaurada) */
    while (pop_pilha(aux, &valor)) {
        push_pilha(destino, valor);
    }

    destruir_pilha(&aux);

    return 1;
}

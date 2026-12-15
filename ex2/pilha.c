#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"


typedef struct No {
    int valor;
    struct No *prox;
} No;


struct Pilha {
    No *topo;
};

Pilha* criar_pilha(void) {

    Pilha *pilha = (Pilha *) malloc(sizeof(Pilha));

    if (pilha == NULL) {
        return NULL;
    }

    pilha->topo = NULL;

    return pilha;
}


void destruir_pilha(Pilha **pilha) {

    if (pilha == NULL || *pilha == NULL) {
        return;
    }

    No *atual = (*pilha)->topo;

    while (atual != NULL) {
        No *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    free(*pilha);

    *pilha = NULL;
}

int empty_pilha(const Pilha *pilha) {

    return pilha == NULL || pilha->topo == NULL;
}

int peek_pilha(const Pilha *pilha, int *valor) {

    if (pilha == NULL || empty_pilha(pilha) || valor == NULL) {
        return 0;
    }

    *valor = pilha->topo->valor;

    return 1;
}

void imprimir_pilha(const Pilha *pilha) {

    if (pilha == NULL || empty_pilha(pilha)) {
        printf("Pilha vazia\n");
        return;
    }

    printf("----- Pilha (topo -> base) -----\n");

    for (const No *p = pilha->topo; p != NULL; p = p->prox) {
        printf("|%d|\n", p->valor);
    }

    printf("--------------------------------\n");
}


int tamanho_pilha(const Pilha *pilha) {

    if (pilha == NULL) {
        return 0;
    }

    int quantidade = 0;

    for (const No *p = pilha->topo; p != NULL; p = p->prox) {
        quantidade++;
    }

    return quantidade;
}


int push_pilha(Pilha *pilha, int valor) {

    if (pilha == NULL || valor <= 0) {
        return 0;
    }

    No *novo = (No *) malloc(sizeof(No));

    if (novo == NULL) {
        return -1;
    }

    novo->valor = valor;
    novo->prox = pilha->topo;
    pilha->topo = novo;

    return 1;
}


int pop_pilha(Pilha *pilha, int *valor) {

    if (pilha == NULL || empty_pilha(pilha) || valor == NULL) {
        return 0;
    }

    No *removido = pilha->topo;

    *valor = removido->valor;
    pilha->topo = removido->prox;

    free(removido);

    return 1;
}


int removerOcorrencias(Pilha *pilha, int valor) {

    if (pilha == NULL) {
        return -1;
    }

    int removidos = 0;
    No **atual = &pilha->topo;

    while (*atual != NULL) {

        if ((*atual)->valor == valor) {
            No *removido = *atual;
            *atual = removido->prox;   
            free(removido);
            removidos++;
        } else {
            atual = &(*atual)->prox;   
        }
    }

    return removidos;
}

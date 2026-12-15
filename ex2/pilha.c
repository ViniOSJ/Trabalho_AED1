#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

/* (a) No da pilha: valor da tarefa + ponteiro para o proximo no */
typedef struct No {
    int valor;
    struct No *prox;
} No;

/* A pilha guarda apenas o ponteiro para o topo.
 * Nao ha campo "tamanho": ele e calculado percorrendo a lista. */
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

/* Libera TODOS os nos e depois a propria pilha */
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

/* (d) Conta os nos com um ponteiro LOCAL: sem variavel global e sem
 * alterar a estrutura (pilha e const, e nada e modificado). */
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

/* (b) push no topo; verifica o malloc */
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

/* (b) pop no topo; libera o no removido */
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

/* (c) Remove todas as ocorrencias de "valor", em qualquer posicao.
 * "atual" e um ponteiro para o ponteiro que aponta para o no examinado
 * (comeca em &topo). Assim remover o topo e remover um no do meio sao
 * o mesmo caso: basta fazer *atual = no->prox. A ordem relativa dos
 * demais nos nao muda porque so religamos os vizinhos. */
int removerOcorrencias(Pilha *pilha, int valor) {

    if (pilha == NULL) {
        return -1;
    }

    int removidos = 0;
    No **atual = &pilha->topo;

    while (*atual != NULL) {

        if ((*atual)->valor == valor) {
            No *removido = *atual;
            *atual = removido->prox;   /* religa; NAO avanca "atual" */
            free(removido);
            removidos++;
        } else {
            atual = &(*atual)->prox;   /* so avanca quando nao removeu */
        }
    }

    return removidos;
}

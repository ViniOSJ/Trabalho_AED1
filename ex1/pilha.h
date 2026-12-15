#ifndef PILHA_H
#define PILHA_H

typedef struct Pilha Pilha;


Pilha *criar_pilha(void);
void destruir_pilha(Pilha **pilha);


void imprimir_pilha(const Pilha *pilha);
int tamanho_pilha(const Pilha *pilha);
int capacidade_pilha(const Pilha *pilha);   
int peek_pilha(const Pilha *pilha, int *valor);


int push_pilha(Pilha *pilha, int valor);
int pop_pilha(Pilha *pilha, int *valor);


int empty_pilha(const Pilha *pilha);
int full_pilha(const Pilha *pilha);


int transferirPilha(Pilha *origem, Pilha *destino);

#endif

#ifndef PILHA_H
#define PILHA_H

typedef struct Pilha Pilha;

// Criar e destruir
Pilha *criar_pilha(void);
void destruir_pilha(Pilha **pilha);

// Consultar e imprimir
void imprimir_pilha(const Pilha *pilha);
int tamanho_pilha(const Pilha *pilha);
int capacidade_pilha(const Pilha *pilha);   // NOVO
int peek_pilha(const Pilha *pilha, int *valor);

// Inserir e remover
int push_pilha(Pilha *pilha, int valor);
int pop_pilha(Pilha *pilha, int *valor);

// Verificacoes
int empty_pilha(const Pilha *pilha);
int full_pilha(const Pilha *pilha);

// Transferencia (NOVO)
// Retornos: 1 = sucesso
//           0 = argumentos invalidos ou destino sem capacidade (nada alterado)
//          -1 = falha ao alocar a pilha auxiliar (nada alterado)
int transferirPilha(Pilha *origem, Pilha *destino);

#endif

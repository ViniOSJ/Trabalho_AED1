#ifndef PILHA_H
#define PILHA_H

/* Pilha dinamica (lista encadeada): cada tarefa e um inteiro positivo. */
typedef struct Pilha Pilha;

// Criar e destruir
Pilha *criar_pilha(void);
void destruir_pilha(Pilha **pilha);

// Consultar e imprimir
void imprimir_pilha(const Pilha *pilha);
int tamanho_pilha(const Pilha *pilha);
int peek_pilha(const Pilha *pilha, int *valor);

// Inserir e remover
// push_pilha: 1 = sucesso
//             0 = pilha NULL ou valor invalido (<= 0)
//            -1 = falha de alocacao (pilha nao alterada)
int push_pilha(Pilha *pilha, int valor);
// pop_pilha: 1 = sucesso, 0 = pilha vazia ou argumento invalido
int pop_pilha(Pilha *pilha, int *valor);

// Remove TODAS as ocorrencias de valor, mantendo a ordem dos demais.
// Retorna a quantidade de elementos removidos (0 se nao havia nenhum)
// ou -1 se a pilha for NULL.
int removerOcorrencias(Pilha *pilha, int valor);

// Verificacao
int empty_pilha(const Pilha *pilha);

#endif

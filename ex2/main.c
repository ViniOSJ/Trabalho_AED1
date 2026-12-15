#include <stdio.h>
#include "pilha.h"

int main(void) {

    Pilha *pilha = criar_pilha();

    if (pilha == NULL) {
        printf("Erro ao criar a pilha!\n");
        return 1;
    }

    int opcao;
    int valor;

    do {

        printf("\n===== MENU PILHA DE TAREFAS =====\n");
        printf("1 - Empilhar tarefa\n");
        printf("2 - Desempilhar tarefa\n");
        printf("3 - Consultar topo\n");
        printf("4 - Imprimir pilha\n");
        printf("5 - Verificar tamanho\n");
        printf("6 - Verificar se esta vazia\n");
        printf("7 - Remover todas as ocorrencias de um valor\n");
        printf("0 - Sair\n");
        printf("=================================\n");

        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida!\n");
            break;
        }

        switch (opcao) {

            case 1: {

                printf("Digite o valor (inteiro positivo): ");

                if (scanf("%d", &valor) != 1) {
                    printf("Entrada invalida!\n");
                    opcao = 0;
                    break;
                }

                int r = push_pilha(pilha, valor);

                if (r == 1) {
                    printf("Tarefa inserida com sucesso!\n");
                } else if (r == 0) {
                    printf("Valor invalido! Use um inteiro positivo.\n");
                } else {
                    printf("Erro de memoria: nao foi possivel inserir!\n");
                }

                break;
            }

            case 2:

                if (pop_pilha(pilha, &valor)) {
                    printf("Tarefa removida: %d\n", valor);
                } else {
                    printf("Pilha vazia!\n");
                }

                break;

            case 3:

                if (peek_pilha(pilha, &valor)) {
                    printf("Tarefa do topo: %d\n", valor);
                } else {
                    printf("Pilha vazia!\n");
                }

                break;

            case 4:

                imprimir_pilha(pilha);

                break;

            case 5:

                printf("Tamanho da pilha: %d\n", tamanho_pilha(pilha));

                break;

            case 6:

                if (empty_pilha(pilha)) {
                    printf("A pilha esta vazia!\n");
                } else {
                    printf("A pilha possui elementos!\n");
                }

                break;

            case 7: {

                printf("Digite o valor a remover: ");

                if (scanf("%d", &valor) != 1) {
                    printf("Entrada invalida!\n");
                    opcao = 0;
                    break;
                }

                int n = removerOcorrencias(pilha, valor);

                if (n > 0) {
                    printf("%d ocorrencia(s) de %d removida(s)!\n", n, valor);
                } else {
                    printf("O valor %d nao esta na pilha.\n", valor);
                }

                break;
            }

            case 0:

                printf("Encerrando programa...\n");

                break;

            default:

                printf("Opcao invalida!\n");

                break;
        }

    } while (opcao != 0);

    destruir_pilha(&pilha);

    return 0;
}

#include <stdio.h>
#include "pilha.h"

int main(void) {

    Pilha *pilha = criar_pilha();
    Pilha *destino = criar_pilha();   /* NOVO: segunda pilha */

    if (pilha == NULL || destino == NULL) {
        printf("Erro ao criar a pilha!\n");
        destruir_pilha(&pilha);
        destruir_pilha(&destino);
        return 1;
    }

    int opcao;
    int valor;

    do {

        printf("\n========== MENU PILHA ==========\n");
        printf("1 - Empilhar elemento\n");
        printf("2 - Desempilhar elemento\n");
        printf("3 - Consultar topo\n");
        printf("4 - Imprimir pilha\n");
        printf("5 - Verificar tamanho\n");
        printf("6 - Verificar se esta vazia\n");
        printf("7 - Verificar se esta cheia\n");
        printf("8 - Transferir pilha para a pilha de destino\n");   /* NOVO */
        printf("9 - Empilhar na pilha de destino\n");               /* NOVO */
        printf("10 - Imprimir pilha de destino\n");                 /* NOVO */
        printf("0 - Sair\n");
        printf("================================\n");

        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida!\n");
            break;
        }

        switch (opcao) {

            case 1:

                printf("Digite o valor: ");

                if (scanf("%d", &valor) != 1) {
                    printf("Entrada invalida!\n");
                    opcao = 0;
                    break;
                }

                if (push_pilha(pilha, valor)) {
                    printf("Elemento inserido com sucesso!\n");
                } else {
                    printf("Nao foi possivel inserir (pilha cheia)!\n");
                }

                break;

            case 2:

                if (pop_pilha(pilha, &valor)) {
                    printf("Elemento removido: %d\n", valor);
                } else {
                    printf("Pilha vazia!\n");
                }

                break;

            case 3:

                if (peek_pilha(pilha, &valor)) {
                    printf("Elemento do topo: %d\n", valor);
                } else {
                    printf("Pilha vazia!\n");
                }

                break;

            case 4:

                imprimir_pilha(pilha);

                break;

            case 5:

                printf("Tamanho da pilha: %d\n",
                       tamanho_pilha(pilha));

                break;

            case 6:

                if (empty_pilha(pilha)) {
                    printf("A pilha esta vazia!\n");
                } else {
                    printf("A pilha possui elementos!\n");
                }

                break;

            case 7:

                if (full_pilha(pilha)) {
                    printf("A pilha esta cheia!\n");
                } else {
                    printf("A pilha nao esta cheia!\n");
                }

                break;

            case 8: {   /* NOVO */

                int r = transferirPilha(pilha, destino);

                if (r == 1) {
                    printf("Transferencia concluida!\n");
                } else if (r == 0) {
                    printf("Transferencia cancelada: destino sem capacidade "
                           "(nenhuma pilha foi alterada).\n");
                } else {
                    printf("Erro de memoria na pilha auxiliar "
                           "(nenhuma pilha foi alterada).\n");
                }

                break;
            }

            case 9:   /* NOVO */

                printf("Digite o valor: ");

                if (scanf("%d", &valor) != 1) {
                    printf("Entrada invalida!\n");
                    opcao = 0;
                    break;
                }

                if (push_pilha(destino, valor)) {
                    printf("Elemento inserido no destino!\n");
                } else {
                    printf("Nao foi possivel inserir (destino cheio)!\n");
                }

                break;

            case 10:   /* NOVO */

                imprimir_pilha(destino);

                break;

            case 0:

                printf("Encerrando programa...\n");

                break;

            default:

                printf("Opcao invalida!\n");

                break;
        }

    } while (opcao != 0);

    destruir_pilha(&pilha);
    destruir_pilha(&destino);

    return 0;
}

#include <stdio.h>
#include "estruturas.h"

int main() {
    Fila fila;
    Pilha historico;

    iniciar_fila(&fila);
    iniciar_pilha(&historico);

    int opcao;

    do {
        exibir_menu();
        scanf("%d", &opcao);
        limpar_saida();

        switch (opcao) {
            case 1:
                cadastrar_visitante(&fila, &historico);
                break;
            case 2:
                exibir_fila(&fila);
                break;
            case 3:
                desenfileirar(&fila);
                break;
            case 4:
                printf("\n--- Historico de Acessos ---\n");
                exibir_historico(&historico);
                break;
            case 0:
                printf("Encerrando sistema :( ...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }

        if (opcao != 0)
            pausar();

    } while (opcao != 0);

    // Libera toda a memoria antes de encerrar
    liberar_fila(&fila);
    liberar_pilha(&historico);

    return 0;
}

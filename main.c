#include <stdio.h>
#include <stdlib.h>
#include "frutas.h"

int main() {

    Venda vendas[MAX_VENDAS];
    int total = 0;
    int opcao;

    carregarBinario(vendas, &total);

    do {

        printf("\n*****************************\n");
        printf(" SISTEMA DE FRUTAS\n");
        printf("*****************************\n");
        printf("1 - Importar arquivo TXT\n");
        printf("2 - Relatorio diario\n");
        printf("3 - Relatorio mensal\n");
        printf("4 - Relatorio anual\n");
        printf("5 - Fruta mais vendida\n");
        printf("6 - Faturamento total\n");
        printf("7 - Salvar em DAT\n");
        printf("8 - Encerrar\n");
        printf("*****************************\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {

            case 1:
                importarTXT(vendas, &total);
                break;

            case 2:
                relatorioDiario(vendas, total);
                break;

            case 3:
                relatorioMensal(vendas, total);
                break;

            case 4:
                relatorioAnual(vendas, total);
                break;

            case 5:
                frutaMaisVendida(vendas, total);
                break;

            case 6:
                faturamentoTotal(vendas, total);
                break;

            case 7:
                salvarBinario(vendas, total);
                break;

            case 8:
                printf("\nEncerrando...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while(opcao != 8);

    return 0;
}
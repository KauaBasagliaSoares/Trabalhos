#include <stdio.h>
#include <string.h>
#include "frutas.h"
#define MAX_VENDAS 1000

void importarTXT(Venda vendas[], int *total) {

    char nomeArquivo[100];

    printf("\nDigite o nome do arquivo (exemplo.txt): ");
    scanf("%99s", nomeArquivo);

    FILE *arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {
        printf("\nErro ao abrir %s\n", nomeArquivo);
        return;
    }

    *total = 0;

    while (fscanf(
        arquivo,
        "%10[^;];%29[^;];%d;%f\n",
        vendas[*total].data,
        vendas[*total].fruta,
        &vendas[*total].quantidade,
        &vendas[*total].preco
    ) == 4) {

        (*total)++;

        if (*total >= MAX_VENDAS)
            break;
    }

    fclose(arquivo);

    printf("\n%d registros importados de %s.\n",
           *total,
           nomeArquivo);
}

void relatorioDiario(Venda vendas[], int total) {

    char data[11];
    float faturamento = 0;
    int encontrou = 0;

    printf("\nDigite a data (dd/mm/aaaa): ");
    scanf("%10s", data);

    printf("\n===== RELATORIO DIARIO =====\n");

    for(int i = 0; i < total; i++) {

        if(strcmp(vendas[i].data, data) == 0) {

            printf("%s | %s | %d unidades | R$ %.2f\n",
                   vendas[i].data,
                   vendas[i].fruta,
                   vendas[i].quantidade,
                   vendas[i].preco);

            faturamento +=
                vendas[i].quantidade *
                vendas[i].preco;

            encontrou = 1;
        }
    }

    if(!encontrou) {
        printf("\nNenhum registro encontrado.\n");
        return;
    }

    printf("\nFaturamento do dia: R$ %.2f\n",
           faturamento);
}

void relatorioMensal(Venda vendas[], int total) {

    char mes[3];
    char ano[5];
    float faturamento = 0;
    int encontrou = 0;

    printf("\nDigite o mes (MM): ");
    scanf("%2s", mes);

    printf("Digite o ano (AAAA): ");
    scanf("%4s", ano);

    printf("\n===== RELATORIO MENSAL =====\n");

    for(int i = 0; i < total; i++) {

        if(strncmp(vendas[i].data + 3, mes, 2) == 0 &&
           strncmp(vendas[i].data + 6, ano, 4) == 0) {

            printf("%s | %s | %d unidades | R$ %.2f\n",
                   vendas[i].data,
                   vendas[i].fruta,
                   vendas[i].quantidade,
                   vendas[i].preco);

            faturamento +=
                vendas[i].quantidade *
                vendas[i].preco;

            encontrou = 1;
        }
    }

    if(!encontrou) {
        printf("\nNenhum registro encontrado.\n");
        return;
    }

    printf("\nFaturamento do mes: R$ %.2f\n",
           faturamento);
}

void relatorioAnual(Venda vendas[], int total) {

    char ano[5];
    float faturamento = 0;
    int encontrou = 0;

    printf("\nDigite o ano (AAAA): ");
    scanf("%4s", ano);

    printf("\n===== RELATORIO ANUAL =====\n");

    for(int i = 0; i < total; i++) {

        if(strncmp(vendas[i].data + 6, ano, 4) == 0) {

            printf("%s | %s | %d unidades | R$ %.2f\n",
                   vendas[i].data,
                   vendas[i].fruta,
                   vendas[i].quantidade,
                   vendas[i].preco);

            faturamento +=
                vendas[i].quantidade *
                vendas[i].preco;

            encontrou = 1;
        }
    }

    if(!encontrou) {
        printf("\nNenhum registro encontrado.\n");
        return;
    }

    printf("\nFaturamento do ano: R$ %.2f\n",
           faturamento);
}

void frutaMaisVendida(Venda vendas[], int total) {

    if(total == 0) {
        printf("\nNenhum dado carregado.\n");
        return;
    }

    int maiorQuantidade = 0;
    char frutaMaisVendida[30];

    for(int i = 0; i < total; i++) {

        int soma = 0;

        for(int j = 0; j < total; j++) {

            if(strcmp(vendas[i].fruta,
                      vendas[j].fruta) == 0) {

                soma += vendas[j].quantidade;
            }
        }

        if(soma > maiorQuantidade) {

            maiorQuantidade = soma;
            strcpy(frutaMaisVendida,
                   vendas[i].fruta);
        }
    }

    printf("\nFruta mais vendida:\n");
    printf("%s\n", frutaMaisVendida);
    printf("%d unidades\n", maiorQuantidade);
}

void faturamentoTotal(Venda vendas[], int total) {

    float totalFaturado = 0;

    for(int i = 0; i < total; i++) {

        totalFaturado +=
            vendas[i].quantidade *
            vendas[i].preco;
    }

    printf("\nFaturamento total: R$ %.2f\n",
           totalFaturado);
}

void salvarBinario(Venda vendas[], int total) {

    FILE *arquivo =
        fopen("relatorio.dat", "wb");

    if(arquivo == NULL) {

        printf("\nErro ao salvar arquivo.\n");
        return;
    }

    fwrite(&total,
           sizeof(int),
           1,
           arquivo);

    fwrite(vendas,
           sizeof(Venda),
           total,
           arquivo);

    fclose(arquivo);

    printf("\nArquivo DAT salvo com sucesso.\n");
}

void carregarBinario(Venda vendas[], int *total) {

    FILE *arquivo =
        fopen("relatorio.dat", "rb");

    if(arquivo == NULL) {

        *total = 0;
        return;
    }

    fread(total,
          sizeof(int),
          1,
          arquivo);

    fread(vendas,
          sizeof(Venda),
          *total,
          arquivo);

    fclose(arquivo);
}
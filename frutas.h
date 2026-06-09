#ifndef FRUTAS_H
#define FRUTAS_H

#define MAX_VENDAS 1000

typedef struct {

    char data[11];
    char fruta[30];
    int quantidade;
    float preco;

} Venda;

void importarTXT(Venda vendas[], int *total);

void relatorioDiario(Venda vendas[], int total);
void relatorioMensal(Venda vendas[], int total);
void relatorioAnual(Venda vendas[], int total);

void frutaMaisVendida(Venda vendas[], int total);
void faturamentoTotal(Venda vendas[], int total);

void salvarBinario(Venda vendas[], int total);
void carregarBinario(Venda vendas[], int *total);

#endif
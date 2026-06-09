#include <stdio.h>
#include <string.h>
#include "estacionamento.h"

void registrarEntrada(Veiculo veiculos[], int *total) {

    Veiculo novo;
    int i;

    printf("\nPlaca: ");
    scanf("%9s", novo.placa);

    for(i = 0; i < *total; i++) {
        if(strcmp(veiculos[i].placa, novo.placa) == 0) {
            printf("\nJa existe um veiculo com essa placa!\n");
            return;
        }
    }

    printf("Marca: ");
    scanf(" %[^\n]", novo.marca);

    printf("Modelo: ");
    scanf(" %[^\n]", novo.modelo);

    novo.vaga = encontrarVagaLivre(veiculos, *total);

    if (novo.vaga == -1) {
        printf("\nNao existem vagas disponiveis!\n");
        return;
    }

    veiculos[*total] = novo;
    (*total)++;

    printf("\nVeiculo estacionado na vaga %d\n", novo.vaga);
}

void registrarSaida(Veiculo veiculos[], int *total) {

    char placa[10];
    int i, encontrado = -1;
    int vagaLiberada;

    printf("\nInforme a placa: ");
    scanf("%s", placa);

    for (i = 0; i < *total; i++) {
        if (strcmp(veiculos[i].placa, placa) == 0) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("\nVeiculo nao encontrado!\n");
        return;
    }

    vagaLiberada = veiculos[encontrado].vaga;

    for (i = encontrado; i < *total - 1; i++) {
        veiculos[i] = veiculos[i + 1];
    }

    (*total)--;

    printf("\nVeiculo removido com sucesso!\n");
    printf("Vaga %d liberada.\n", vagaLiberada);
}

void buscarVeiculo(Veiculo veiculos[], int total) {

    char placa[10];
    int i;

    printf("\nDigite a placa: ");
    scanf("%s", placa);

    for (i = 0; i < total; i++) {

        if (strcmp(veiculos[i].placa, placa) == 0) {

            printf("\n===== VEICULO =====\n");
            printf("Placa : %s\n", veiculos[i].placa);
            printf("Marca : %s\n", veiculos[i].marca);
            printf("Modelo: %s\n", veiculos[i].modelo);
            printf("Vaga  : %02d\n", veiculos[i].vaga);

            return;
        }
    }

    printf("\nVeiculo nao encontrado!\n");
}

void listarVeiculos(Veiculo veiculos[], int total) {

    int i;

    if (total == 0) {
        printf("\nNenhum veiculo cadastrado.\n");
        return;
    }

    printf("\n===== VEICULOS ESTACIONADOS =====\n");

    for (i = 0; i < total; i++) {

        printf("\nVeiculo %d\n", i + 1);
        printf("Placa : %s\n", veiculos[i].placa);
        printf("Marca : %s\n", veiculos[i].marca);
        printf("Modelo: %s\n", veiculos[i].modelo);
        printf("Vaga  : %02d\n", veiculos[i].vaga);
    }
}

void alterarCadastro(Veiculo veiculos[], int total) {

    char placa[10];
    int i;

    printf("\nDigite a placa do veiculo: ");
    scanf("%s", placa);

    for (i = 0; i < total; i++) {

        if (strcmp(veiculos[i].placa, placa) == 0) {

            printf("\nNova marca: ");
            scanf(" %[^\n]", veiculos[i].marca);

            printf("Novo modelo: ");
            scanf(" %[^\n]", veiculos[i].modelo);

            printf("\nCadastro atualizado!\n");
            return;
        }
    }

    printf("\nVeiculo nao encontrado!\n");
}

void mostrarVagasLivres(int total) {

    printf("\nVagas livres: %d\n", MAX_VAGAS - total);
}

void mostrarVagasOcupadas(int total) {

    printf("\nVagas ocupadas: %d\n", total);
}

void mostrarMapa(Veiculo veiculos[], int total) {

    printf("\n===== MAPA DO ESTACIONAMENTO =====\n\n");

    for (int vaga = 1; vaga <= MAX_VAGAS; vaga++) {

        int ocupada = 0;

        for (int i = 0; i < total; i++) {
            if (veiculos[i].vaga == vaga) {
                ocupada = 1;
                break;
            }
        }

        if (ocupada)
            printf("[%02d X] ", vaga);
        else
            printf("[%02d L] ", vaga);

        if (vaga % 5 == 0)
            printf("\n");
    }

    printf("\n");
}

int encontrarVagaLivre(Veiculo veiculos[], int total) {

    int vaga, i;
    int ocupada;

    for (vaga = 1; vaga <= MAX_VAGAS; vaga++) {

        ocupada = 0;

        for (i = 0; i < total; i++) {

            if (veiculos[i].vaga == vaga) {
                ocupada = 1;
                break;
            }
        }

        if (!ocupada) {
            return vaga;
        }
    }

    return -1;
}

void salvarDados(Veiculo veiculos[], int total) {

    FILE *arquivo = fopen("estacionamento.txt", "w");

    if (arquivo == NULL) {
        printf("\nErro ao salvar arquivo.\n");
        return;
    }

    fprintf(arquivo, "%d\n", total);

    for(int i = 0; i < total; i++) {

        fprintf(
            arquivo,
            "%s;%s;%s;%d\n",
            veiculos[i].placa,
            veiculos[i].marca,
            veiculos[i].modelo,
            veiculos[i].vaga
        );
    }

    fclose(arquivo);
}

void carregarDados(Veiculo veiculos[], int *total) {

    FILE *arquivo = fopen("estacionamento.txt", "r");

    if (arquivo == NULL) {
        *total = 0;
        return;
    }

    fscanf(arquivo, "%d\n", total);

    for(int i = 0; i < *total; i++) {

        fscanf(
            arquivo,
            "%9[^;];%29[^;];%29[^;];%d\n",
            veiculos[i].placa,
            veiculos[i].marca,
            veiculos[i].modelo,
            &veiculos[i].vaga
        );
    }

    fclose(arquivo);
}
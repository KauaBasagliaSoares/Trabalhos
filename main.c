#include <stdio.h>
#include <stdlib.h>
#include "estacionamento.h"

int main() {
    Veiculo veiculos[MAX_VAGAS];
    int totalVeiculos = 0;
    int opcao;

    carregarDados(veiculos, &totalVeiculos);

    do {
        printf("\n=================================\n");
        printf("      SISTEMA ESTACIONAMENTO\n");
        printf("=================================\n");
        printf("1 - Registrar Entrada\n");
        printf("2 - Registrar Saida\n");
        printf("3 - Buscar Veiculo\n");
        printf("4 - Listar Veiculos\n");
        printf("5 - Mostrar Vagas Livres\n");
        printf("6 - Mostrar Vagas Ocupadas\n");
        printf("7 - Alterar Cadastro\n");
        printf("8 - Mapa do Estacionamento\n");
        printf("9 - Salvar e Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                registrarEntrada(veiculos, &totalVeiculos);
                break;

            case 2:
                registrarSaida(veiculos, &totalVeiculos);
                break;

            case 3:
                buscarVeiculo(veiculos, totalVeiculos);
                break;

            case 4:
                listarVeiculos(veiculos, totalVeiculos);
                break;

            case 5:
                mostrarVagasLivres(totalVeiculos);
                break;

            case 6:
                mostrarVagasOcupadas(totalVeiculos);
                break;

            case 7:
                alterarCadastro(veiculos, totalVeiculos);
                break;

            case 8:
                mostrarMapa(veiculos, totalVeiculos);
                break;

            case 9:
                salvarDados(veiculos, totalVeiculos);
                printf("\nDados salvos com sucesso!\n");
                printf("Encerrando sistema...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while(opcao != 9);

    return 0;
}
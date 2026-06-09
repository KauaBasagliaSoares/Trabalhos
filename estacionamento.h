#ifndef ESTACIONAMENTO_H
#define ESTACIONAMENTO_H

#define MAX_VAGAS 50

typedef struct {
    char placa[10];
    char marca[30];
    char modelo[30];
    int vaga;
} Veiculo;

void registrarEntrada(Veiculo veiculos[], int *total);
void registrarSaida(Veiculo veiculos[], int *total);
void buscarVeiculo(Veiculo veiculos[], int total);
void listarVeiculos(Veiculo veiculos[], int total);
void alterarCadastro(Veiculo veiculos[], int total);

void mostrarVagasLivres(int total);
void mostrarVagasOcupadas(int total);
void mostrarMapa(Veiculo veiculos[], int total);

int encontrarVagaLivre(Veiculo veiculos[], int total);

void salvarDados(Veiculo veiculos[], int total);
void carregarDados(Veiculo veiculos[], int *total);

#endif
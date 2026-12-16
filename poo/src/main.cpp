/**
 * @file main.cpp
 * @brief Ponto de entrada do programa.
 *
 * main tem apenas a responsabilidade de criar o controlador principal e iniciar
 * a aplicacao. As regras da urna estao distribuidas pelas classes do projeto.
 */
#include "servicos/SistemaUrna.h"

int main() {
    SistemaUrna sistema;
    sistema.executar();
    return 0;
}

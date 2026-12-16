#ifndef URNAPOO_VOTO_H
#define URNAPOO_VOTO_H

#include "Cargo.h"
#include <string>

/**
 * @file Voto.h
 * @brief Representa uma escolha registrada para um cargo.
 *
 * A escolha contem o numero do candidato ou a palavra "BRANCO". De proposito,
 * o modelo nao possui nome, ID ou codigo do eleitor, mantendo separados o
 * cadastro de eleitores e o conjunto de votos nesta simulacao.
 */
class Voto {
private:
    Cargo cargo_;
    std::string escolha_;

public:
    Voto(Cargo cargo, const std::string& escolha);

    Cargo getCargo() const;
    const std::string& getEscolha() const;
};

#endif // URNAPOO_VOTO_H

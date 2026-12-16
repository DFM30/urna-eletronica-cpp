#ifndef URNAPOO_CANDIDATO_H
#define URNAPOO_CANDIDATO_H

#include "Cargo.h"
#include <string>

/**
 * @file Candidato.h
 * @brief Representa um candidato registrado para um cargo.
 *
 * Cada candidato possui cargo, numero de votacao e nome. Os atributos ficam
 * privados e sao consultados por getters, aplicando encapsulamento.
 */
class Candidato {
private:
    Cargo cargo_;
    std::string numero_;
    std::string nome_;

public:
    Candidato(Cargo cargo, const std::string& numero, const std::string& nome);

    Cargo getCargo() const;
    const std::string& getNumero() const;
    const std::string& getNome() const;
};

#endif // URNAPOO_CANDIDATO_H

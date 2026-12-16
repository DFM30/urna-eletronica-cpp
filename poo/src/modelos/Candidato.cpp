#include "modelos/Candidato.h"

Candidato::Candidato(Cargo cargo, const std::string& numero, const std::string& nome)
    : cargo_(cargo), numero_(numero), nome_(nome) {}

Cargo Candidato::getCargo() const { return cargo_; }
const std::string& Candidato::getNumero() const { return numero_; }
const std::string& Candidato::getNome() const { return nome_; }

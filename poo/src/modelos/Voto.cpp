#include "modelos/Voto.h"

Voto::Voto(Cargo cargo, const std::string& escolha) : cargo_(cargo), escolha_(escolha) {}
Cargo Voto::getCargo() const { return cargo_; }
const std::string& Voto::getEscolha() const { return escolha_; }

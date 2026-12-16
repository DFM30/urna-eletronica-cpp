#include "modelos/Eleicao.h"

#include <algorithm>

Eleicao::Eleicao(const std::string& nome, const std::vector<Cargo>& cargos, bool encerrada)
    : nome_(nome), cargosAtivos_(cargos), encerrada_(encerrada) {}

const std::string& Eleicao::getNome() const { return nome_; }
const std::vector<Cargo>& Eleicao::getCargosAtivos() const { return cargosAtivos_; }
bool Eleicao::estaEncerrada() const { return encerrada_; }

bool Eleicao::estaConfigurada() const {
    return !nome_.empty() && !cargosAtivos_.empty();
}

bool Eleicao::possuiCargo(Cargo cargo) const {
    return std::find(cargosAtivos_.begin(), cargosAtivos_.end(), cargo) != cargosAtivos_.end();
}

void Eleicao::definirNome(const std::string& nome) { nome_ = nome; }

void Eleicao::definirCargos(const std::vector<Cargo>& cargos) {
    cargosAtivos_.clear();
    // Remove duplicidades e preserva a ordem recebida.
    for (Cargo cargo : cargos) {
        if (!possuiCargo(cargo)) cargosAtivos_.push_back(cargo);
    }
}

void Eleicao::encerrar() { encerrada_ = true; }
void Eleicao::reabrir() { encerrada_ = false; }

#ifndef URNAPOO_ELEICAO_H
#define URNAPOO_ELEICAO_H

#include "Cargo.h"
#include <string>
#include <vector>

/**
 * @file Eleicao.h
 * @brief Modelo que representa a configuracao e a situacao de uma eleicao.
 *
 * A classe guarda o nome, os cargos habilitados e se a votacao foi encerrada.
 * A configuracao e considerada valida quando ha um nome e pelo menos um cargo.
 */
class Eleicao {
private:
    std::string nome_;
    std::vector<Cargo> cargosAtivos_;
    bool encerrada_ = false;

public:
    Eleicao() = default;
    Eleicao(const std::string& nome, const std::vector<Cargo>& cargos, bool encerrada = false);

    const std::string& getNome() const;
    const std::vector<Cargo>& getCargosAtivos() const;
    bool estaEncerrada() const;
    bool estaConfigurada() const;
    bool possuiCargo(Cargo cargo) const;

    void definirNome(const std::string& nome);
    void definirCargos(const std::vector<Cargo>& cargos);
    void encerrar();
    void reabrir();
};

#endif // URNAPOO_ELEICAO_H

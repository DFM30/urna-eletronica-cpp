#ifndef URNAPOO_CARGO_H
#define URNAPOO_CARGO_H

#include <string>
#include <vector>

/**
 * @file Cargo.h
 * @brief Define os cargos que podem fazer parte de uma eleicao.
 *
 * Um enum class evita que o programa dependa de numeros magicos (0, 1, 2...)
 * para identificar um cargo. Isso tambem impede o erro da versao procedural,
 * na qual o cargo Intendente podia ser interpretado como Prefeito.
 */

enum class Cargo {
    Presidente,
    Governador,
    Prefeito,
    Intendente
};

/** Converte o valor interno do cargo para o texto usado nos arquivos TXT. */
inline std::string cargoParaTexto(Cargo cargo) {
    switch (cargo) {
        case Cargo::Presidente: return "Presidente";
        case Cargo::Governador: return "Governador";
        case Cargo::Prefeito: return "Prefeito";
        case Cargo::Intendente: return "Intendente";
    }
    return "Desconhecido";
}

/**
 * Converte um texto para Cargo.
 * @return true quando o texto representa um cargo conhecido; false caso contrario.
 */
inline bool textoParaCargo(const std::string& texto, Cargo& cargo) {
    // Os TXT de candidatos e votos usam a primeira letra maiuscula. O arquivo
    // eleicao.txt da versao procedural usa as chaves inteiramente em maiusculo.
    // Aceitar as duas grafias mantem a compatibilidade com dados anteriores.
    if (texto == "Presidente" || texto == "PRESIDENTE") { cargo = Cargo::Presidente; return true; }
    if (texto == "Governador" || texto == "GOVERNADOR") { cargo = Cargo::Governador; return true; }
    if (texto == "Prefeito" || texto == "PREFEITO") { cargo = Cargo::Prefeito; return true; }
    if (texto == "Intendente" || texto == "INTENDENTE") { cargo = Cargo::Intendente; return true; }
    return false;
}

/** Devolve a chave em maiusculas usada no arquivo eleicao.txt legado. */
inline std::string cargoParaChaveArquivo(Cargo cargo) {
    switch (cargo) {
        case Cargo::Presidente: return "PRESIDENTE";
        case Cargo::Governador: return "GOVERNADOR";
        case Cargo::Prefeito: return "PREFEITO";
        case Cargo::Intendente: return "INTENDENTE";
    }
    return "DESCONHECIDO";
}

/** Retorna os cargos na ordem fixa utilizada durante a votacao. */
inline std::vector<Cargo> todosOsCargosEmOrdem() {
    return {Cargo::Presidente, Cargo::Governador, Cargo::Prefeito, Cargo::Intendente};
}

#endif // URNAPOO_CARGO_H

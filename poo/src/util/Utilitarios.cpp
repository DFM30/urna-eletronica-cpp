#include "util/Utilitarios.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>

std::string Utilitarios::trim(const std::string& texto) {
    const std::string espacos = " \t\r\n";
    const std::size_t inicio = texto.find_first_not_of(espacos);
    if (inicio == std::string::npos) return "";
    const std::size_t fim = texto.find_last_not_of(espacos);
    return texto.substr(inicio, fim - inicio + 1);
}

std::string Utilitarios::paraMaiusculo(std::string texto) {
    std::transform(texto.begin(), texto.end(), texto.begin(),
        [](unsigned char caractere) { return static_cast<char>(std::toupper(caractere)); });
    return texto;
}

std::string Utilitarios::limparCampo(std::string texto) {
    texto = trim(texto);
    // O caractere | separa colunas nos arquivos TXT. Ele e substituido para
    // impedir que um nome quebre a estrutura de uma linha armazenada.
    std::replace(texto.begin(), texto.end(), '|', '/');
    return texto;
}

std::string Utilitarios::lerTexto(const std::string& pergunta) {
    std::string valor;
    std::cout << pergunta;
    std::getline(std::cin, valor);
    return trim(valor);
}

bool Utilitarios::confirmar(const std::string& pergunta) {
    while (true) {
        const std::string resposta = paraMaiusculo(lerTexto(pergunta + " (S/N): "));
        if (resposta == "S") return true;
        if (resposta == "N") return false;
        std::cout << "Resposta invalida. Digite S ou N.\n";
    }
}

bool Utilitarios::numeroValido(const std::string& numero) {
    if (numero.empty() || numero.size() > 5) return false;
    return std::all_of(numero.begin(), numero.end(),
        [](unsigned char caractere) { return std::isdigit(caractere); });
}

bool Utilitarios::codigoValido(const std::string& codigo) {
    if (codigo.size() != 6 || codigo[3] != '-') return false;
    for (int i = 0; i < 3; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(codigo[i]))) return false;
    }
    for (int i = 4; i < 6; ++i) {
        if (!std::isupper(static_cast<unsigned char>(codigo[i]))) return false;
    }
    return true;
}

std::string Utilitarios::gerarIdInterno(const std::vector<Eleitor>& eleitores) {
    unsigned maior = 0;
    for (const Eleitor& eleitor : eleitores) {
        const std::string& id = eleitor.getIdInterno();
        if (id.rfind("ELE", 0) != 0) continue;
        try {
            maior = std::max(maior, static_cast<unsigned>(std::stoul(id.substr(3))));
        } catch (...) {
            // Um ID antigo ou corrompido nao impede a leitura dos demais cadastros.
        }
    }
    std::ostringstream saida;
    saida << "ELE" << std::setw(6) << std::setfill('0') << (maior + 1);
    return saida.str();
}

std::string Utilitarios::gerarCodigoAleatorio(const std::vector<Eleitor>& eleitores) {
    std::random_device dispositivo;
    std::mt19937 gerador(dispositivo());
    std::uniform_int_distribution<int> digito(0, 999);
    std::uniform_int_distribution<int> letra(0, 25);

    for (int tentativa = 0; tentativa < 10000; ++tentativa) {
        std::ostringstream codigo;
        codigo << std::setw(3) << std::setfill('0') << digito(gerador)
               << '-' << static_cast<char>('A' + letra(gerador))
               << static_cast<char>('A' + letra(gerador));

        const std::string gerado = codigo.str();
        const bool existe = std::any_of(eleitores.begin(), eleitores.end(),
            [&gerado](const Eleitor& eleitor) { return eleitor.getCodigo() == gerado; });
        if (!existe) return gerado;
    }
    return "";
}

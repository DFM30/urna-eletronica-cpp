#ifndef URNAPOO_UTILITARIOS_H
#define URNAPOO_UTILITARIOS_H

#include "modelos/Eleitor.h"
#include <string>
#include <vector>

/**
 * @file Utilitarios.h
 * @brief Funcoes auxiliares reutilizadas por diferentes partes do sistema.
 *
 * A classe nao guarda estado. Seus metodos sao static, portanto podem ser
 * chamados sem criar um objeto Utilitarios.
 */
class Utilitarios {
public:
    static std::string trim(const std::string& texto);
    static std::string paraMaiusculo(std::string texto);
    static std::string limparCampo(std::string texto);
    static std::string lerTexto(const std::string& pergunta);
    static bool confirmar(const std::string& pergunta);
    static bool numeroValido(const std::string& numero);
    static bool codigoValido(const std::string& codigo);
    static std::string gerarIdInterno(const std::vector<Eleitor>& eleitores);
    static std::string gerarCodigoAleatorio(const std::vector<Eleitor>& eleitores);
};

#endif // URNAPOO_UTILITARIOS_H

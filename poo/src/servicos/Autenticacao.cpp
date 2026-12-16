#include "servicos/Autenticacao.h"
#include <cstdlib>

bool Autenticacao::validarSenha(const std::string& senha) const {
    const char* configurada = std::getenv("URNA_DEMO_PASSWORD");
    return configurada && *configurada && senha == configurada;
}

#ifndef URNAPOO_AUTENTICACAO_H
#define URNAPOO_AUTENTICACAO_H

#include <string>

/**
 * @file Autenticacao.h
 * @brief Verifica a senha usada para acessar funcoes exclusivas do mesario.
 *
 * ATENCAO: a verificacao de senha por variavel de ambiente e apenas didatica. Nao representa um
 * mecanismo de seguranca adequado para um sistema eleitoral real.
 */
class Autenticacao {
public:
    bool validarSenha(const std::string& senha) const;
};

#endif // URNAPOO_AUTENTICACAO_H

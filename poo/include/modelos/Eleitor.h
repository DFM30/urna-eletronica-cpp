#ifndef URNAPOO_ELEITOR_H
#define URNAPOO_ELEITOR_H

#include <string>

/**
 * @file Eleitor.h
 * @brief Representa uma pessoa autorizada a utilizar a urna nesta simulacao.
 *
 * O identificador interno e usado pelo mesario para localizar o cadastro.
 * O codigo eleitoral e entregue ao eleitor e pode ser utilizado uma unica vez.
 * O codigo nao e incluido no objeto Voto nem no arquivo votos.txt.
 */
class Eleitor {
private:
    std::string idInterno_;
    std::string nome_;
    std::string codigo_;
    bool votou_ = false;

public:
    Eleitor(const std::string& idInterno, const std::string& nome,
            const std::string& codigo = "", bool votou = false);

    const std::string& getIdInterno() const;
    const std::string& getNome() const;
    const std::string& getCodigo() const;
    bool jaVotou() const;
    bool possuiCodigo() const;

    void definirCodigo(const std::string& codigo);
    void marcarComoVotou();
};

#endif // URNAPOO_ELEITOR_H

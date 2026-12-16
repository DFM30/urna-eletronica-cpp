#ifndef URNAPOO_SISTEMA_URNA_H
#define URNAPOO_SISTEMA_URNA_H

#include "modelos/Eleicao.h"
#include "persistencia/RepositorioArquivos.h"
#include "servicos/Autenticacao.h"
#include <optional>
#include <string>
#include <vector>

/**
 * @file SistemaUrna.h
 * @brief Controlador principal: coordena menus, regras e objetos do sistema.
 *
 * Esta classe representa a aplicacao em execucao. Ela recebe os dados digitados,
 * valida as operacoes, solicita persistencia ao RepositorioArquivos e apresenta
 * mensagens. A interface permanece no console para manter o projeto simples.
 */
class SistemaUrna {
private:
    Eleicao eleicao_;
    RepositorioArquivos repositorio_;
    Autenticacao autenticacao_;

    bool autenticarMesario();
    void exibirMenu() const;
    void configurarEleicao();
    void cadastrarCandidato();
    void exibirCandidatos() const;
    void cadastrarEleitor();
    void gerarCodigoEleitor();
    void listarEleitores();
    void votarNaUrna();
    void consultarQuantidadeVotos();
    void exibirResultados();
    void encerrarVotacao();

    std::optional<Cargo> escolherCargo() const;
    bool numeroJaCadastrado(const std::vector<Candidato>& candidatos,
                            Cargo cargo, const std::string& numero) const;
    void exibirCandidatosDoCargo(const std::vector<Candidato>& candidatos, Cargo cargo) const;
    bool todosOsCargosTemCandidatos(const std::vector<Candidato>& candidatos) const;

public:
    /** Carrega uma eleicao existente e inicia o ciclo de menu. */
    void executar();
};

#endif // URNAPOO_SISTEMA_URNA_H

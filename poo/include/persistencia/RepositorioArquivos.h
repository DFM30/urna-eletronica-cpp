#ifndef URNAPOO_REPOSITORIO_ARQUIVOS_H
#define URNAPOO_REPOSITORIO_ARQUIVOS_H

#include "modelos/Candidato.h"
#include "modelos/Eleicao.h"
#include "modelos/Eleitor.h"
#include "modelos/Voto.h"
#include <string>
#include <vector>

/**
 * @file RepositorioArquivos.h
 * @brief Centraliza toda a leitura e gravacao dos arquivos TXT.
 *
 * A camada de servicos nao precisa conhecer ofstream, ifstream, separadores
 * ou nomes fisicos de arquivos: ela solicita operacoes a esta classe.
 * Os arquivos sao criados na pasta de trabalho em que o programa e executado.
 */
class RepositorioArquivos {
private:
    const std::string arquivoEleicao_ = "eleicao.txt";
    const std::string arquivoCandidatos_ = "candidatos.txt";
    const std::string arquivoEleitores_ = "eleitores.txt";
    const std::string arquivoVotos_ = "votos.txt";

public:
    bool salvarEleicao(const Eleicao& eleicao) const;
    bool carregarEleicao(Eleicao& eleicao) const;

    std::vector<Candidato> carregarCandidatos() const;
    bool adicionarCandidato(const Candidato& candidato) const;

    std::vector<Eleitor> carregarEleitores() const;
    bool salvarEleitores(const std::vector<Eleitor>& eleitores) const;

    std::vector<Voto> carregarVotos() const;
    bool registrarVotos(const std::vector<Voto>& votos) const;

    /** Cria/zera os arquivos de dados para iniciar uma nova eleicao. */
    bool prepararArquivosDeNovaEleicao() const;
};

#endif // URNAPOO_REPOSITORIO_ARQUIVOS_H

#include "persistencia/RepositorioArquivos.h"

#include <fstream>
#include <sstream>

bool RepositorioArquivos::salvarEleicao(const Eleicao& eleicao) const {
    std::ofstream arquivo(arquivoEleicao_, std::ios::trunc);
    if (!arquivo) return false;

    arquivo << "NOME=" << eleicao.getNome() << '\n';
    // Mantem o formato de configuracao da versao anterior para facilitar
    // a leitura de eleicao.txt ja existente.
    for (Cargo cargo : todosOsCargosEmOrdem()) {
        arquivo << cargoParaChaveArquivo(cargo) << '=' << (eleicao.possuiCargo(cargo) ? 1 : 0) << '\n';
    }
    arquivo << "ENCERRADA=" << (eleicao.estaEncerrada() ? 1 : 0) << '\n';
    return static_cast<bool>(arquivo);
}

bool RepositorioArquivos::carregarEleicao(Eleicao& eleicao) const {
    std::ifstream arquivo(arquivoEleicao_);
    if (!arquivo) return false;

    std::string nome;
    bool encerrada = false;
    std::vector<Cargo> cargos;
    std::string linha;

    while (std::getline(arquivo, linha)) {
        const std::size_t separador = linha.find('=');
        if (separador == std::string::npos) continue;

        const std::string chave = linha.substr(0, separador);
        const std::string valor = linha.substr(separador + 1);
        if (chave == "NOME") {
            nome = valor;
        } else if (chave == "ENCERRADA") {
            encerrada = (valor == "1");
        } else {
            Cargo cargo;
            if (textoParaCargo(chave, cargo) && valor == "1") cargos.push_back(cargo);
        }
    }

    Eleicao carregada(nome, cargos, encerrada);
    if (!carregada.estaConfigurada()) return false;
    eleicao = carregada;
    return true;
}

std::vector<Candidato> RepositorioArquivos::carregarCandidatos() const {
    std::vector<Candidato> candidatos;
    std::ifstream arquivo(arquivoCandidatos_);
    std::string linha;

    while (std::getline(arquivo, linha)) {
        std::stringstream fluxo(linha);
        std::string textoCargo, numero, nome;
        Cargo cargo;
        if (std::getline(fluxo, textoCargo, '|') &&
            std::getline(fluxo, numero, '|') &&
            std::getline(fluxo, nome) && textoParaCargo(textoCargo, cargo)) {
            candidatos.emplace_back(cargo, numero, nome);
        }
    }
    return candidatos;
}

bool RepositorioArquivos::adicionarCandidato(const Candidato& candidato) const {
    std::ofstream arquivo(arquivoCandidatos_, std::ios::app);
    if (!arquivo) return false;
    arquivo << cargoParaTexto(candidato.getCargo()) << '|'
            << candidato.getNumero() << '|' << candidato.getNome() << '\n';
    return static_cast<bool>(arquivo);
}

std::vector<Eleitor> RepositorioArquivos::carregarEleitores() const {
    std::vector<Eleitor> eleitores;
    std::ifstream arquivo(arquivoEleitores_);
    std::string linha;

    while (std::getline(arquivo, linha)) {
        std::stringstream fluxo(linha);
        std::string id, nome, codigo, votou;
        if (std::getline(fluxo, id, '|') &&
            std::getline(fluxo, nome, '|') &&
            std::getline(fluxo, codigo, '|') &&
            std::getline(fluxo, votou)) {
            eleitores.emplace_back(id, nome, codigo, votou == "1");
        }
    }
    return eleitores;
}

bool RepositorioArquivos::salvarEleitores(const std::vector<Eleitor>& eleitores) const {
    std::ofstream arquivo(arquivoEleitores_, std::ios::trunc);
    if (!arquivo) return false;

    for (const Eleitor& eleitor : eleitores) {
        arquivo << eleitor.getIdInterno() << '|' << eleitor.getNome() << '|'
                << eleitor.getCodigo() << '|' << (eleitor.jaVotou() ? 1 : 0) << '\n';
    }
    return static_cast<bool>(arquivo);
}

std::vector<Voto> RepositorioArquivos::carregarVotos() const {
    std::vector<Voto> votos;
    std::ifstream arquivo(arquivoVotos_);
    std::string linha;

    while (std::getline(arquivo, linha)) {
        std::stringstream fluxo(linha);
        std::string textoCargo, escolha;
        Cargo cargo;
        if (std::getline(fluxo, textoCargo, '|') &&
            std::getline(fluxo, escolha) && textoParaCargo(textoCargo, cargo)) {
            votos.emplace_back(cargo, escolha);
        }
    }
    return votos;
}

bool RepositorioArquivos::registrarVotos(const std::vector<Voto>& votos) const {
    std::ofstream arquivo(arquivoVotos_, std::ios::app);
    if (!arquivo) return false;

    for (const Voto& voto : votos) {
        arquivo << cargoParaTexto(voto.getCargo()) << '|'
                << voto.getEscolha() << '\n';
    }
    return static_cast<bool>(arquivo);
}

bool RepositorioArquivos::prepararArquivosDeNovaEleicao() const {
    std::ofstream candidatos(arquivoCandidatos_, std::ios::trunc);
    std::ofstream eleitores(arquivoEleitores_, std::ios::trunc);
    std::ofstream votos(arquivoVotos_, std::ios::trunc);
    return static_cast<bool>(candidatos) && static_cast<bool>(eleitores) && static_cast<bool>(votos);
}

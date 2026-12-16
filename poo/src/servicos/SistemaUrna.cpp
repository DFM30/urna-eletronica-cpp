#include "servicos/SistemaUrna.h"

#include "modelos/Candidato.h"
#include "modelos/Eleitor.h"
#include "modelos/Voto.h"
#include "util/Utilitarios.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <numeric>
#include <sstream>

bool SistemaUrna::autenticarMesario() {
    const std::string senha = Utilitarios::lerTexto("Digite a senha do mesario: ");
    if (autenticacao_.validarSenha(senha)) {
        std::cout << "Acesso autorizado.\n";
        return true;
    }
    std::cout << "Senha incorreta. Acesso negado.\n";
    return false;
}

void SistemaUrna::exibirMenu() const {
    std::cout << "\n\n============================================\n"
              << "          SISTEMA DE URNA ELETRONICA\n"
              << "============================================\n";
    if (eleicao_.estaConfigurada()) {
        std::cout << "Eleicao: " << eleicao_.getNome() << '\n'
                  << "Status: " << (eleicao_.estaEncerrada() ? "ENCERRADA" : "ABERTA") << '\n';
    } else {
        std::cout << "Nenhuma eleicao configurada.\n";
    }
    std::cout << "--------------------------------------------\n";

    if (!eleicao_.estaConfigurada()) {
        std::cout << "1 - Configurar eleicao (mesario)\n"
                  << "0 - Sair\n";
        return;
    }

    std::cout << "1  - Cadastrar candidato (mesario)\n"
              << "2  - Exibir candidatos\n"
              << "3  - Cadastrar eleitor (mesario)\n"
              << "4  - Gerar codigo eleitoral (mesario)\n"
              << "5  - Listar eleitores e codigos (mesario)\n"
              << "6  - Ir a urna / votar\n"
              << "7  - Consultar quantidade de votos (mesario)\n"
              << "8  - Exibir resultado (mesario)\n"
              << "9  - Encerrar votacao (mesario)\n"
              << "0  - Sair do sistema\n";
}

void SistemaUrna::executar() {
    repositorio_.carregarEleicao(eleicao_);

    std::cout << "Sistema de Urna Eletronica - simulacao educacional\n"
              << "Os dados serao salvos em arquivos TXT na pasta do programa.\n";

    std::string opcao;
    do {
        exibirMenu();
        opcao = Utilitarios::lerTexto("Escolha uma opcao: ");

        if (!eleicao_.estaConfigurada()) {
            if (opcao == "1") configurarEleicao();
            else if (opcao == "0") std::cout << "Sistema encerrado.\n";
            else std::cout << "Opcao invalida. Configure a eleicao primeiro.\n";
            continue;
        }

        if (opcao == "1") cadastrarCandidato();
        else if (opcao == "2") exibirCandidatos();
        else if (opcao == "3") cadastrarEleitor();
        else if (opcao == "4") gerarCodigoEleitor();
        else if (opcao == "5") listarEleitores();
        else if (opcao == "6") votarNaUrna();
        else if (opcao == "7") consultarQuantidadeVotos();
        else if (opcao == "8") exibirResultados();
        else if (opcao == "9") encerrarVotacao();
        else if (opcao == "0") std::cout << "Sistema encerrado. A eleicao e os dados foram preservados.\n";
        else std::cout << "Opcao invalida. Tente novamente.\n";
    } while (opcao != "0");
}

void SistemaUrna::configurarEleicao() {
    if (eleicao_.estaConfigurada()) {
        std::cout << "A eleicao ja foi configurada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    std::cout << "\n=== CONFIGURACAO DA ELEICAO ===\n";
    const std::string nome = Utilitarios::limparCampo(Utilitarios::lerTexto("Nome da votacao: "));
    if (nome.empty()) {
        std::cout << "O nome da votacao nao pode ficar vazio.\n";
        return;
    }

    std::vector<Cargo> cargos;
    if (Utilitarios::confirmar("Incluir o cargo de Presidente?")) cargos.push_back(Cargo::Presidente);
    if (Utilitarios::confirmar("Incluir o cargo de Governador?")) cargos.push_back(Cargo::Governador);
    if (Utilitarios::confirmar("Incluir o cargo de Prefeito?")) cargos.push_back(Cargo::Prefeito);
    if (Utilitarios::confirmar("Incluir o cargo de Intendente?")) cargos.push_back(Cargo::Intendente);

    if (cargos.empty()) {
        std::cout << "Selecione pelo menos um cargo. Configuracao cancelada.\n";
        return;
    }

    Eleicao nova(nome, cargos, false);
    if (!repositorio_.salvarEleicao(nova)) {
        std::cout << "Erro ao salvar a configuracao da eleicao.\n";
        return;
    }
    if (!repositorio_.prepararArquivosDeNovaEleicao()) {
        std::cout << "A configuracao foi salva, mas houve falha ao preparar os arquivos de dados.\n";
        return;
    }

    eleicao_ = nova;
    std::cout << "Eleicao configurada com sucesso!\nOrdem dos cargos: ";
    for (std::size_t i = 0; i < eleicao_.getCargosAtivos().size(); ++i) {
        std::cout << cargoParaTexto(eleicao_.getCargosAtivos()[i])
                  << (i + 1 < eleicao_.getCargosAtivos().size() ? " -> " : "\n");
    }
}

std::optional<Cargo> SistemaUrna::escolherCargo() const {
    const auto& cargos = eleicao_.getCargosAtivos();
    std::cout << "\nEscolha o cargo:\n";
    for (std::size_t i = 0; i < cargos.size(); ++i) {
        std::cout << (i + 1) << " - " << cargoParaTexto(cargos[i]) << '\n';
    }

    const std::string entrada = Utilitarios::lerTexto("Opcao: ");
    if (entrada.empty() || !std::all_of(entrada.begin(), entrada.end(),
        [](unsigned char c) { return std::isdigit(c); })) return std::nullopt;

    try {
        const unsigned long opcao = std::stoul(entrada);
        if (opcao < 1 || opcao > cargos.size()) return std::nullopt;
        return cargos[static_cast<std::size_t>(opcao - 1)];
    } catch (...) {
        return std::nullopt;
    }
}

bool SistemaUrna::numeroJaCadastrado(const std::vector<Candidato>& candidatos,
                                      Cargo cargo, const std::string& numero) const {
    return std::any_of(candidatos.begin(), candidatos.end(),
        [cargo, &numero](const Candidato& candidato) {
            return candidato.getCargo() == cargo && candidato.getNumero() == numero;
        });
}

void SistemaUrna::cadastrarCandidato() {
    if (!eleicao_.estaConfigurada() || eleicao_.estaEncerrada()) {
        std::cout << "Nao e possivel cadastrar candidato: eleicao inexistente ou encerrada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    const std::optional<Cargo> cargoEscolhido = escolherCargo();
    if (!cargoEscolhido.has_value()) {
        std::cout << "Opcao de cargo invalida.\n";
        return;
    }

    const std::string numero = Utilitarios::lerTexto("Numero do candidato (1 a 5 digitos): ");
    if (!Utilitarios::numeroValido(numero)) {
        std::cout << "Numero invalido. Utilize de 1 a 5 digitos.\n";
        return;
    }

    const auto candidatos = repositorio_.carregarCandidatos();
    if (numeroJaCadastrado(candidatos, *cargoEscolhido, numero)) {
        std::cout << "Este numero ja esta cadastrado para este cargo.\n";
        return;
    }

    const std::string nome = Utilitarios::limparCampo(Utilitarios::lerTexto("Nome completo do candidato: "));
    if (nome.empty()) {
        std::cout << "O nome nao pode ficar vazio.\n";
        return;
    }

    const Candidato candidato(*cargoEscolhido, numero, nome);
    if (repositorio_.adicionarCandidato(candidato))
        std::cout << "Candidato cadastrado com sucesso.\n";
    else
        std::cout << "Falha ao gravar candidato.\n";
}

void SistemaUrna::exibirCandidatosDoCargo(const std::vector<Candidato>& candidatos, Cargo cargo) const {
    std::cout << "\n--- " << cargoParaTexto(cargo) << " ---\n";
    bool encontrou = false;
    for (const Candidato& candidato : candidatos) {
        if (candidato.getCargo() == cargo) {
            std::cout << "Numero: " << candidato.getNumero()
                      << " | Candidato: " << candidato.getNome() << '\n';
            encontrou = true;
        }
    }
    if (!encontrou) std::cout << "Nenhum candidato cadastrado para este cargo.\n";
}

void SistemaUrna::exibirCandidatos() const {
    if (!eleicao_.estaConfigurada()) {
        std::cout << "Configure uma eleicao primeiro.\n";
        return;
    }
    std::cout << "\n=== CANDIDATOS: " << eleicao_.getNome() << " ===\n";
    const auto candidatos = repositorio_.carregarCandidatos();
    for (Cargo cargo : eleicao_.getCargosAtivos()) exibirCandidatosDoCargo(candidatos, cargo);
}

void SistemaUrna::cadastrarEleitor() {
    if (!eleicao_.estaConfigurada() || eleicao_.estaEncerrada()) {
        std::cout << "Nao e possivel cadastrar eleitor: eleicao inexistente ou encerrada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    const std::string nome = Utilitarios::limparCampo(Utilitarios::lerTexto("Nome completo do eleitor: "));
    if (nome.empty()) {
        std::cout << "O nome nao pode ficar vazio.\n";
        return;
    }

    auto eleitores = repositorio_.carregarEleitores();
    const std::string id = Utilitarios::gerarIdInterno(eleitores);
    eleitores.emplace_back(id, nome);

    if (repositorio_.salvarEleitores(eleitores)) {
        std::cout << "Eleitor cadastrado. Identificador interno: " << id << '\n'
                  << "Agora utilize a opcao de gerar codigo de votacao.\n";
    } else {
        std::cout << "Erro ao salvar o cadastro do eleitor.\n";
    }
}

void SistemaUrna::gerarCodigoEleitor() {
    if (!eleicao_.estaConfigurada() || eleicao_.estaEncerrada()) {
        std::cout << "Nao e possivel gerar codigo: eleicao inexistente ou encerrada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    auto eleitores = repositorio_.carregarEleitores();
    std::vector<std::size_t> pendentes;
    std::cout << "\n=== ELEITORES SEM CODIGO ===\n";
    for (std::size_t i = 0; i < eleitores.size(); ++i) {
        if (!eleitores[i].possuiCodigo() && !eleitores[i].jaVotou()) {
            std::cout << eleitores[i].getIdInterno() << " | " << eleitores[i].getNome() << '\n';
            pendentes.push_back(i);
        }
    }
    if (pendentes.empty()) {
        std::cout << "Nao ha eleitores aguardando codigo.\n";
        return;
    }

    const std::string id = Utilitarios::paraMaiusculo(
        Utilitarios::lerTexto("Digite o identificador interno do eleitor: "));
    const auto encontrado = std::find_if(pendentes.begin(), pendentes.end(),
        [&eleitores, &id](std::size_t indice) { return eleitores[indice].getIdInterno() == id; });
    if (encontrado == pendentes.end()) {
        std::cout << "Identificador nao encontrado na lista de eleitores pendentes.\n";
        return;
    }

    const std::string codigo = Utilitarios::gerarCodigoAleatorio(eleitores);
    if (codigo.empty()) {
        std::cout << "Nao foi possivel gerar um codigo disponivel.\n";
        return;
    }

    const std::size_t indice = *encontrado;
    eleitores[indice].definirCodigo(codigo);
    if (repositorio_.salvarEleitores(eleitores)) {
        std::cout << "Codigo gerado para " << eleitores[indice].getNome() << ": " << codigo << '\n'
                  << "Entregue este codigo ao eleitor. Ele sera aceito uma unica vez.\n";
    } else {
        std::cout << "Erro ao salvar o codigo. Tente novamente.\n";
    }
}

void SistemaUrna::listarEleitores() {
    if (!eleicao_.estaConfigurada()) {
        std::cout << "Configure uma eleicao primeiro.\n";
        return;
    }
    if (!autenticarMesario()) return;

    const auto eleitores = repositorio_.carregarEleitores();
    std::cout << "\n=== CADASTRO DE ELEITORES (ACESSO DO MESARIO) ===\n";
    if (eleitores.empty()) {
        std::cout << "Nenhum eleitor cadastrado.\n";
        return;
    }
    for (const Eleitor& eleitor : eleitores) {
        std::cout << eleitor.getIdInterno() << " | " << eleitor.getNome()
                  << " | Codigo: " << (eleitor.possuiCodigo() ? eleitor.getCodigo() : "PENDENTE")
                  << " | Situacao: " << (eleitor.jaVotou() ? "VOTOU" : "NAO VOTOU") << '\n';
    }
}

bool SistemaUrna::todosOsCargosTemCandidatos(const std::vector<Candidato>& candidatos) const {
    for (Cargo cargo : eleicao_.getCargosAtivos()) {
        const bool encontrou = std::any_of(candidatos.begin(), candidatos.end(),
            [cargo](const Candidato& candidato) { return candidato.getCargo() == cargo; });
        if (!encontrou) {
            std::cout << "Ainda nao ha candidato cadastrado para: " << cargoParaTexto(cargo) << '\n';
            return false;
        }
    }
    return true;
}

void SistemaUrna::votarNaUrna() {
    if (!eleicao_.estaConfigurada() || eleicao_.estaEncerrada()) {
        std::cout << "A urna nao esta disponivel para votacao.\n";
        return;
    }

    const auto candidatos = repositorio_.carregarCandidatos();
    if (!todosOsCargosTemCandidatos(candidatos)) return;

    const std::string codigo = Utilitarios::paraMaiusculo(
        Utilitarios::lerTexto("Informe seu codigo eleitoral (000-AA): "));
    if (!Utilitarios::codigoValido(codigo)) {
        std::cout << "Formato invalido. O codigo deve seguir o padrao 000-AA.\n";
        return;
    }

    auto eleitores = repositorio_.carregarEleitores();
    const auto eleitorEncontrado = std::find_if(eleitores.begin(), eleitores.end(),
        [&codigo](const Eleitor& eleitor) { return eleitor.getCodigo() == codigo; });
    if (eleitorEncontrado == eleitores.end()) {
        std::cout << "Codigo nao cadastrado. Procure o mesario.\n";
        return;
    }
    if (eleitorEncontrado->jaVotou()) {
        std::cout << "Este codigo ja foi utilizado. Voto nao autorizado.\n";
        return;
    }

    std::vector<Voto> votosDaSessao;
    std::cout << "\n========================================\n"
              << " ELEICAO: " << eleicao_.getNome() << "\n"
              << "========================================\n";

    for (Cargo cargo : eleicao_.getCargosAtivos()) {
        std::cout << "\n----------------------------------------\n"
                  << " VOCE ESTA VOTANDO PARA: " << Utilitarios::paraMaiusculo(cargoParaTexto(cargo)) << "\n"
                  << "----------------------------------------\n";
        exibirCandidatosDoCargo(candidatos, cargo);

        while (true) {
            const std::string escolha = Utilitarios::paraMaiusculo(
                Utilitarios::lerTexto("Digite o numero do candidato ou B para voto em branco: "));
            if (escolha == "B") {
                votosDaSessao.emplace_back(cargo, "BRANCO");
                std::cout << "Voto em branco registrado para " << cargoParaTexto(cargo) << ".\n";
                break;
            }

            const bool candidatoEncontrado = std::any_of(candidatos.begin(), candidatos.end(),
                [cargo, &escolha](const Candidato& candidato) {
                    return candidato.getCargo() == cargo && candidato.getNumero() == escolha;
                });
            if (candidatoEncontrado) {
                votosDaSessao.emplace_back(cargo, escolha);
                std::cout << "Voto registrado para " << cargoParaTexto(cargo) << ".\n";
                break;
            }
            std::cout << "Numero invalido para este cargo. Tente novamente.\n";
        }
    }

    // Primeiro grava a cedula sem identificador do eleitor; depois marca o
    // codigo como utilizado no cadastro. Uma falha entre as duas gravacoes
    // pode exigir verificacao manual dos TXT, conforme explicado no README.
    if (!repositorio_.registrarVotos(votosDaSessao)) {
        std::cout << "Erro ao registrar os votos. Informe o mesario.\n";
        return;
    }

    eleitorEncontrado->marcarComoVotou();
    if (!repositorio_.salvarEleitores(eleitores)) {
        std::cout << "ATENCAO: os votos foram gravados, mas nao foi possivel atualizar o cadastro. "
                  << "O mesario deve verificar os arquivos antes de continuar.\n";
        return;
    }
    std::cout << "\nVOTACAO CONCLUIDA! Obrigado por participar.\n";
}

void SistemaUrna::consultarQuantidadeVotos() {
    if (!eleicao_.estaConfigurada()) {
        std::cout << "Configure uma eleicao primeiro.\n";
        return;
    }
    if (!autenticarMesario()) return;

    const auto votos = repositorio_.carregarVotos();
    std::cout << "\n=== QUANTIDADE DE VOTOS POR CARGO ===\n";
    for (Cargo cargo : eleicao_.getCargosAtivos()) {
        const auto total = std::count_if(votos.begin(), votos.end(),
            [cargo](const Voto& voto) { return voto.getCargo() == cargo; });
        std::cout << cargoParaTexto(cargo) << ": " << total << " voto(s) registrado(s).\n";
    }
}

void SistemaUrna::exibirResultados() {
    if (!eleicao_.estaConfigurada()) {
        std::cout << "Configure uma eleicao primeiro.\n";
        return;
    }
    if (!autenticarMesario()) return;

    const auto candidatos = repositorio_.carregarCandidatos();
    const auto votos = repositorio_.carregarVotos();
    std::cout << "\n========================================\n"
              << " RESULTADO: " << eleicao_.getNome() << "\n"
              << " Situacao: " << (eleicao_.estaEncerrada() ? "ENCERRADA" : "PARCIAL - EM ANDAMENTO") << "\n"
              << "========================================\n";

    for (Cargo cargo : eleicao_.getCargosAtivos()) {
        std::cout << "\n--- " << Utilitarios::paraMaiusculo(cargoParaTexto(cargo)) << " ---\n";
        int maiorNumeroVotos = -1;
        std::vector<std::string> lideres;
        int totalCargo = 0;
        int votosBrancos = 0;

        for (const Candidato& candidato : candidatos) {
            if (candidato.getCargo() != cargo) continue;
            const auto quantidade = static_cast<int>(std::count_if(votos.begin(), votos.end(),
                [&cargo, &candidato](const Voto& voto) {
                    return voto.getCargo() == cargo && voto.getEscolha() == candidato.getNumero();
                }));
            totalCargo += quantidade;
            std::cout << candidato.getNumero() << " - " << candidato.getNome()
                      << ": " << quantidade << " voto(s)\n";

            if (quantidade > maiorNumeroVotos) {
                maiorNumeroVotos = quantidade;
                lideres.clear();
                lideres.push_back(candidato.getNome());
            } else if (quantidade == maiorNumeroVotos) {
                lideres.push_back(candidato.getNome());
            }
        }

        votosBrancos = static_cast<int>(std::count_if(votos.begin(), votos.end(),
            [cargo](const Voto& voto) { return voto.getCargo() == cargo && voto.getEscolha() == "BRANCO"; }));
        totalCargo += votosBrancos;
        std::cout << "Votos em branco: " << votosBrancos << '\n'
                  << "Total de votos para " << cargoParaTexto(cargo) << ": " << totalCargo << '\n';

        if (maiorNumeroVotos <= 0) {
            std::cout << "Resultado para candidatos: nenhum voto computado.\n";
        } else if (lideres.size() == 1) {
            std::cout << "Maior votacao: " << lideres.front() << " (" << maiorNumeroVotos << " voto(s)).\n";
        } else {
            std::cout << "Empate na maior votacao entre: ";
            for (std::size_t i = 0; i < lideres.size(); ++i) {
                std::cout << lideres[i] << (i + 1 < lideres.size() ? ", " : "");
            }
            std::cout << " (" << maiorNumeroVotos << " voto(s)).\n";
        }
    }
}

void SistemaUrna::encerrarVotacao() {
    if (!eleicao_.estaConfigurada()) {
        std::cout << "Nao existe eleicao configurada.\n";
        return;
    }
    if (eleicao_.estaEncerrada()) {
        std::cout << "Esta eleicao ja esta encerrada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    std::cout << "Esta acao impede novos votos e novos cadastros nesta eleicao.\n";
    if (!Utilitarios::confirmar("Deseja realmente encerrar a votacao")) {
        std::cout << "Encerramento cancelado.\n";
        return;
    }

    eleicao_.encerrar();
    if (repositorio_.salvarEleicao(eleicao_)) {
        std::cout << "VOTACAO ENCERRADA COM SUCESSO.\n"
                  << "O mesario ja pode consultar o resultado final.\n";
    } else {
        eleicao_.reabrir();
        std::cout << "Erro ao salvar o encerramento. A votacao continua aberta.\n";
    }
}

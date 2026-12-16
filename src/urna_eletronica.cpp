#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ============================================================
// URNA ELETRONICA - SIMULACAO EDUCACIONAL EM C++17
// Os votos ficam separados do cadastro dos eleitores.
// ============================================================

const string ARQ_ELEICAO = "eleicao.txt";
const string ARQ_CANDIDATOS = "candidatos.txt";
const string ARQ_ELEITORES = "eleitores.txt";
const string ARQ_VOTOS = "votos.txt";

const string PRESIDENTE = "Presidente";
const string GOVERNADOR = "Governador";
const string PREFEITO = "Prefeito";

struct Eleicao {
    string nome;
    bool presidente = false;
    bool governador = false;
    bool prefeito = false;
    bool encerrada = false;
    bool configurada = false;
};

struct Candidato {
    string cargo;
    string numero;
    string nome;
};

struct Eleitor {
    string idInterno;
    string nome;
    string codigo;
    bool votou = false;
};

struct Voto {
    string cargo;
    string escolha; // numero do candidato ou "BRANCO"
};

string trim(const string& texto) {
    const string espacos = " \t\r\n";
    size_t inicio = texto.find_first_not_of(espacos);
    if (inicio == string::npos) return "";
    size_t fim = texto.find_last_not_of(espacos);
    return texto.substr(inicio, fim - inicio + 1);
}

string maiusculo(string texto) {
    transform(texto.begin(), texto.end(), texto.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return texto;
}

string limparCampo(string texto) {
    texto = trim(texto);
    // O caractere | separa os campos nos arquivos TXT.
    replace(texto.begin(), texto.end(), '|', '/');
    return texto;
}

string lerTexto(const string& pergunta) {
    string valor;
    cout << pergunta;
    getline(cin, valor);
    return trim(valor);
}

bool confirmar(const string& pergunta) {
    while (true) {
        string resposta = maiusculo(lerTexto(pergunta + " (S/N): "));
        if (resposta == "S") return true;
        if (resposta == "N") return false;
        cout << "Resposta invalida. Digite S ou N.\n";
    }
}

bool autenticarMesario() {
    const char* senhaConfigurada = std::getenv("URNA_DEMO_PASSWORD");
    if (!senhaConfigurada || !*senhaConfigurada) {
        cout << "Configure a variavel de ambiente URNA_DEMO_PASSWORD.\n";
        return false;
    }
    string senha = lerTexto("Digite a senha do mesario: ");
    if (senha == senhaConfigurada) {
        cout << "Acesso autorizado.\n";
        return true;
    }
    cout << "Senha incorreta. Acesso negado.\n";
    return false;
}

vector<string> cargosAtivos(const Eleicao& eleicao) {
    vector<string> cargos;
    // A ordem das votacoes e sempre esta, independentemente da configuracao.
    if (eleicao.presidente) cargos.push_back(PRESIDENTE);
    if (eleicao.governador) cargos.push_back(GOVERNADOR);
    if (eleicao.prefeito) cargos.push_back(PREFEITO);
    return cargos;
}

bool cargoAtivo(const Eleicao& eleicao, const string& cargo) {
    if (cargo == PRESIDENTE) return eleicao.presidente;
    if (cargo == GOVERNADOR) return eleicao.governador;
    if (cargo == PREFEITO) return eleicao.prefeito;
    return false;
}

bool salvarEleicao(const Eleicao& eleicao) {
    ofstream arquivo(ARQ_ELEICAO, ios::trunc);
    if (!arquivo) return false;
    arquivo << "NOME=" << eleicao.nome << '\n';
    arquivo << "PRESIDENTE=" << eleicao.presidente << '\n';
    arquivo << "GOVERNADOR=" << eleicao.governador << '\n';
    arquivo << "PREFEITO=" << eleicao.prefeito << '\n';
    arquivo << "ENCERRADA=" << eleicao.encerrada << '\n';
    return static_cast<bool>(arquivo);
}

bool carregarEleicao(Eleicao& eleicao) {
    ifstream arquivo(ARQ_ELEICAO);
    if (!arquivo) return false;

    string linha;
    while (getline(arquivo, linha)) {
        size_t separador = linha.find('=');
        if (separador == string::npos) continue;
        string chave = linha.substr(0, separador);
        string valor = linha.substr(separador + 1);

        if (chave == "NOME") eleicao.nome = valor;
        else if (chave == "PRESIDENTE") eleicao.presidente = (valor == "1");
        else if (chave == "GOVERNADOR") eleicao.governador = (valor == "1");
        else if (chave == "PREFEITO") eleicao.prefeito = (valor == "1");
        else if (chave == "ENCERRADA") eleicao.encerrada = (valor == "1");
    }

    eleicao.configurada = !eleicao.nome.empty() && !cargosAtivos(eleicao).empty();
    return eleicao.configurada;
}

bool configurarEleicao(Eleicao& eleicao) {
    if (eleicao.configurada) {
        cout << "A eleicao ja foi configurada.\n";
        return false;
    }
    if (!autenticarMesario()) return false;

    cout << "\n=== CONFIGURACAO DA ELEICAO ===\n";
    string nome = limparCampo(lerTexto("Nome da votacao: "));
    if (nome.empty()) {
        cout << "O nome da votacao nao pode ficar vazio.\n";
        return false;
    }

    Eleicao nova;
    nova.nome = nome;
    nova.presidente = confirmar("Incluir o cargo de Presidente?");
    nova.governador = confirmar("Incluir o cargo de Governador?");
    nova.prefeito = confirmar("Incluir o cargo de Prefeito?");
    nova.encerrada = false;
    nova.configurada = true;

    if (cargosAtivos(nova).empty()) {
        cout << "Selecione pelo menos um cargo. Configuracao cancelada.\n";
        return false;
    }

    if (!salvarEleicao(nova)) {
        cout << "Erro ao salvar a configuracao da eleicao.\n";
        return false;
    }

    // Inicia os arquivos de dados para esta eleicao.
    ofstream(ARQ_CANDIDATOS, ios::trunc).close();
    ofstream(ARQ_ELEITORES, ios::trunc).close();
    ofstream(ARQ_VOTOS, ios::trunc).close();
    eleicao = nova;

    cout << "Eleicao configurada com sucesso!\n";
    cout << "Ordem dos cargos: ";
    vector<string> cargos = cargosAtivos(eleicao);
    for (size_t i = 0; i < cargos.size(); ++i) {
        cout << cargos[i] << (i + 1 < cargos.size() ? " -> " : "\n");
    }
    return true;
}

vector<Candidato> carregarCandidatos() {
    vector<Candidato> candidatos;
    ifstream arquivo(ARQ_CANDIDATOS);
    string linha;
    while (getline(arquivo, linha)) {
        stringstream ss(linha);
        Candidato candidato;
        if (getline(ss, candidato.cargo, '|') &&
            getline(ss, candidato.numero, '|') &&
            getline(ss, candidato.nome)) {
            candidatos.push_back(candidato);
        }
    }
    return candidatos;
}

vector<Eleitor> carregarEleitores() {
    vector<Eleitor> eleitores;
    ifstream arquivo(ARQ_ELEITORES);
    string linha;
    while (getline(arquivo, linha)) {
        stringstream ss(linha);
        Eleitor eleitor;
        string votou;
        if (getline(ss, eleitor.idInterno, '|') &&
            getline(ss, eleitor.nome, '|') &&
            getline(ss, eleitor.codigo, '|') &&
            getline(ss, votou)) {
            eleitor.votou = (votou == "1");
            eleitores.push_back(eleitor);
        }
    }
    return eleitores;
}

vector<Voto> carregarVotos() {
    vector<Voto> votos;
    ifstream arquivo(ARQ_VOTOS);
    string linha;
    while (getline(arquivo, linha)) {
        stringstream ss(linha);
        Voto voto;
        if (getline(ss, voto.cargo, '|') && getline(ss, voto.escolha)) {
            votos.push_back(voto);
        }
    }
    return votos;
}

bool salvarEleitores(const vector<Eleitor>& eleitores) {
    ofstream arquivo(ARQ_ELEITORES, ios::trunc);
    if (!arquivo) return false;
    for (const Eleitor& eleitor : eleitores) {
        arquivo << eleitor.idInterno << '|' << eleitor.nome << '|'
                << eleitor.codigo << '|' << (eleitor.votou ? 1 : 0) << '\n';
    }
    return static_cast<bool>(arquivo);
}

bool numeroValido(const string& numero) {
    if (numero.empty() || numero.size() > 5) return false;
    return all_of(numero.begin(), numero.end(),
                  [](unsigned char c) { return isdigit(c); });
}

bool codigoValido(const string& codigo) {
    if (codigo.size() != 6 || codigo[3] != '-') return false;
    for (int i = 0; i < 3; ++i) {
        if (!isdigit(static_cast<unsigned char>(codigo[i]))) return false;
    }
    for (int i = 4; i < 6; ++i) {
        if (!isupper(static_cast<unsigned char>(codigo[i]))) return false;
    }
    return true;
}

bool numeroJaCadastrado(const vector<Candidato>& candidatos,
                        const string& cargo, const string& numero) {
    for (const Candidato& candidato : candidatos) {
        if (candidato.cargo == cargo && candidato.numero == numero) return true;
    }
    return false;
}

void exibirCandidatosDoCargo(const vector<Candidato>& candidatos,
                             const string& cargo) {
    cout << "\n--- " << cargo << " ---\n";
    bool encontrou = false;
    for (const Candidato& candidato : candidatos) {
        if (candidato.cargo == cargo) {
            cout << "Numero: " << candidato.numero
                 << " | Candidato: " << candidato.nome << '\n';
            encontrou = true;
        }
    }
    if (!encontrou) cout << "Nenhum candidato cadastrado para este cargo.\n";
}

void exibirCandidatos(const Eleicao& eleicao) {
    if (!eleicao.configurada) {
        cout << "Configure uma eleicao primeiro.\n";
        return;
    }
    cout << "\n=== CANDIDATOS: " << eleicao.nome << " ===\n";
    vector<Candidato> candidatos = carregarCandidatos();
    for (const string& cargo : cargosAtivos(eleicao)) {
        exibirCandidatosDoCargo(candidatos, cargo);
    }
}

int escolherCargo(const Eleicao& eleicao) {
    vector<string> cargos = cargosAtivos(eleicao);
    cout << "\nEscolha o cargo:\n";
    for (size_t i = 0; i < cargos.size(); ++i) {
        cout << i + 1 << " - " << cargos[i] << '\n';
    }
    string entrada = lerTexto("Opcao: ");
    if (entrada.size() != 1 || !isdigit(static_cast<unsigned char>(entrada[0]))) return -1;
    int opcao = entrada[0] - '0';
    if (opcao < 1 || opcao > static_cast<int>(cargos.size())) return -1;
    // Retorna a posicao na lista geral: 0 presidente, 1 governador, 2 prefeito.
    string escolhido = cargos[static_cast<size_t>(opcao - 1)];
    if (escolhido == PRESIDENTE) return 0;
    if (escolhido == GOVERNADOR) return 1;
    return 2;
}

string cargoPorIndice(int indice) {
    if (indice == 0) return PRESIDENTE;
    if (indice == 1) return GOVERNADOR;
    return PREFEITO;
}

void cadastrarCandidato(const Eleicao& eleicao) {
    if (!eleicao.configurada || eleicao.encerrada) {
        cout << "Nao e possivel cadastrar candidato: eleicao inexistente ou encerrada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    int indice = escolherCargo(eleicao);
    if (indice < 0) {
        cout << "Opcao de cargo invalida.\n";
        return;
    }
    string cargo = cargoPorIndice(indice);
    if (!cargoAtivo(eleicao, cargo)) {
        cout << "Este cargo nao esta habilitado nesta eleicao.\n";
        return;
    }

    string numero = lerTexto("Numero do candidato (1 a 5 digitos): ");
    if (!numeroValido(numero)) {
        cout << "Numero invalido. Utilize de 1 a 5 digitos.\n";
        return;
    }
    vector<Candidato> candidatos = carregarCandidatos();
    if (numeroJaCadastrado(candidatos, cargo, numero)) {
        cout << "Este numero ja esta cadastrado para este cargo.\n";
        return;
    }

    string nome = limparCampo(lerTexto("Nome completo do candidato: "));
    if (nome.empty()) {
        cout << "O nome nao pode ficar vazio.\n";
        return;
    }

    ofstream arquivo(ARQ_CANDIDATOS, ios::app);
    if (!arquivo) {
        cout << "Erro ao abrir o arquivo de candidatos.\n";
        return;
    }
    arquivo << cargo << '|' << numero << '|' << nome << '\n';
    cout << (arquivo ? "Candidato cadastrado com sucesso.\n" : "Falha ao gravar candidato.\n");
}

string gerarIdInterno(const vector<Eleitor>& eleitores) {
    unsigned maior = 0;
    for (const Eleitor& eleitor : eleitores) {
        if (eleitor.idInterno.rfind("ELE", 0) == 0) {
            try {
                unsigned n = static_cast<unsigned>(stoul(eleitor.idInterno.substr(3)));
                maior = max(maior, n);
            } catch (...) {
                // Ignora identificadores fora do padrao.
            }
        }
    }
    ostringstream saida;
    saida << "ELE" << setw(6) << setfill('0') << (maior + 1);
    return saida.str();
}

void cadastrarEleitor(const Eleicao& eleicao) {
    if (!eleicao.configurada || eleicao.encerrada) {
        cout << "Nao e possivel cadastrar eleitor: eleicao inexistente ou encerrada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    string nome = limparCampo(lerTexto("Nome completo do eleitor: "));
    if (nome.empty()) {
        cout << "O nome nao pode ficar vazio.\n";
        return;
    }

    vector<Eleitor> eleitores = carregarEleitores();
    Eleitor novo;
    novo.idInterno = gerarIdInterno(eleitores);
    novo.nome = nome;
    novo.codigo = ""; // O codigo eleitoral sera gerado em uma etapa separada.
    novo.votou = false;
    eleitores.push_back(novo);

    if (salvarEleitores(eleitores)) {
        cout << "Eleitor cadastrado. Identificador interno: " << novo.idInterno << '\n';
        cout << "Agora utilize a opcao de gerar codigo de votacao.\n";
    } else {
        cout << "Erro ao salvar o cadastro do eleitor.\n";
    }
}

bool codigoExiste(const vector<Eleitor>& eleitores, const string& codigo) {
    for (const Eleitor& eleitor : eleitores) {
        if (eleitor.codigo == codigo) return true;
    }
    return false;
}

string gerarCodigoAleatorio(const vector<Eleitor>& eleitores) {
    random_device rd;
    mt19937 gerador(rd());
    uniform_int_distribution<int> digito(0, 999);
    uniform_int_distribution<int> letra(0, 25);

    for (int tentativa = 0; tentativa < 10000; ++tentativa) {
        ostringstream codigo;
        codigo << setw(3) << setfill('0') << digito(gerador)
               << '-' << static_cast<char>('A' + letra(gerador))
               << static_cast<char>('A' + letra(gerador));
        if (!codigoExiste(eleitores, codigo.str())) return codigo.str();
    }
    return ""; // Extremamente improvavel: muitas tentativas sem codigo livre.
}

void gerarCodigoEleitor(const Eleicao& eleicao) {
    if (!eleicao.configurada || eleicao.encerrada) {
        cout << "Nao e possivel gerar codigo: eleicao inexistente ou encerrada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    vector<Eleitor> eleitores = carregarEleitores();
    vector<size_t> pendentes;
    cout << "\n=== ELEITORES SEM CODIGO ===\n";
    for (size_t i = 0; i < eleitores.size(); ++i) {
        if (eleitores[i].codigo.empty() && !eleitores[i].votou) {
            cout << eleitores[i].idInterno << " | " << eleitores[i].nome << '\n';
            pendentes.push_back(i);
        }
    }
    if (pendentes.empty()) {
        cout << "Nao ha eleitores aguardando codigo.\n";
        return;
    }

    string id = maiusculo(lerTexto("Digite o identificador interno do eleitor: "));
    size_t indice = eleitores.size();
    for (size_t i : pendentes) {
        if (eleitores[i].idInterno == id) {
            indice = i;
            break;
        }
    }
    if (indice == eleitores.size()) {
        cout << "Identificador nao encontrado na lista de eleitores pendentes.\n";
        return;
    }

    string codigo = gerarCodigoAleatorio(eleitores);
    if (codigo.empty()) {
        cout << "Nao foi possivel gerar um codigo disponivel.\n";
        return;
    }
    eleitores[indice].codigo = codigo;
    if (salvarEleitores(eleitores)) {
        cout << "Codigo gerado para " << eleitores[indice].nome << ": " << codigo << '\n';
        cout << "Entregue este codigo ao eleitor. Ele sera aceito uma unica vez.\n";
    } else {
        cout << "Erro ao salvar o codigo. Tente novamente.\n";
    }
}

void listarEleitores(const Eleicao& eleicao) {
    if (!eleicao.configurada) {
        cout << "Configure uma eleicao primeiro.\n";
        return;
    }
    if (!autenticarMesario()) return;

    vector<Eleitor> eleitores = carregarEleitores();
    cout << "\n=== CADASTRO DE ELEITORES (ACESSO DO MESARIO) ===\n";
    if (eleitores.empty()) {
        cout << "Nenhum eleitor cadastrado.\n";
        return;
    }
    for (const Eleitor& eleitor : eleitores) {
        cout << eleitor.idInterno << " | " << eleitor.nome
             << " | Codigo: " << (eleitor.codigo.empty() ? "PENDENTE" : eleitor.codigo)
             << " | Situacao: " << (eleitor.votou ? "VOTOU" : "NAO VOTOU") << '\n';
    }
}

bool todosOsCargosTemCandidatos(const Eleicao& eleicao) {
    vector<Candidato> candidatos = carregarCandidatos();
    for (const string& cargo : cargosAtivos(eleicao)) {
        bool encontrou = false;
        for (const Candidato& candidato : candidatos) {
            if (candidato.cargo == cargo) {
                encontrou = true;
                break;
            }
        }
        if (!encontrou) {
            cout << "Ainda nao ha candidato cadastrado para: " << cargo << '\n';
            return false;
        }
    }
    return true;
}

bool registrarVotos(const vector<Voto>& novosVotos) {
    ofstream arquivo(ARQ_VOTOS, ios::app);
    if (!arquivo) return false;
    for (const Voto& voto : novosVotos) {
        arquivo << voto.cargo << '|' << voto.escolha << '\n';
    }
    return static_cast<bool>(arquivo);
}

// Recebe um codigo, apresenta os cargos habilitados em sequencia e registra
// apenas cargo + escolha. O codigo do eleitor nunca e gravado em votos.txt.
void votarNaUrna(const Eleicao& eleicao) {
    if (!eleicao.configurada || eleicao.encerrada) {
        cout << "A urna nao esta disponivel para votacao.\n";
        return;
    }
    if (!todosOsCargosTemCandidatos(eleicao)) return;

    string codigo = maiusculo(lerTexto("Informe seu codigo eleitoral (000-AA): "));
    if (!codigoValido(codigo)) {
        cout << "Formato invalido. O codigo deve seguir o padrao 000-AA.\n";
        return;
    }

    vector<Eleitor> eleitores = carregarEleitores();
    size_t indiceEleitor = eleitores.size();
    for (size_t i = 0; i < eleitores.size(); ++i) {
        if (eleitores[i].codigo == codigo) {
            indiceEleitor = i;
            break;
        }
    }
    if (indiceEleitor == eleitores.size()) {
        cout << "Codigo nao cadastrado. Procure o mesario.\n";
        return;
    }
    if (eleitores[indiceEleitor].votou) {
        cout << "Este codigo ja foi utilizado. Voto nao autorizado.\n";
        return;
    }

    vector<Candidato> candidatos = carregarCandidatos();
    vector<Voto> votosDaSessao;
    cout << "\n========================================\n";
    cout << " ELEICAO: " << eleicao.nome << "\n";
    cout << "========================================\n";

    for (const string& cargo : cargosAtivos(eleicao)) {
        cout << "\n----------------------------------------\n";
        cout << " VOCE ESTA VOTANDO PARA: " << maiusculo(cargo) << "\n";
        cout << "----------------------------------------\n";
        exibirCandidatosDoCargo(candidatos, cargo);

        while (true) {
            string escolha = maiusculo(lerTexto("Digite o numero do candidato ou B para voto em branco: "));
            if (escolha == "B") {
                votosDaSessao.push_back({cargo, "BRANCO"});
                cout << "Voto em branco registrado para " << cargo << ".\n";
                break;
            }
            bool candidatoEncontrado = false;
            for (const Candidato& candidato : candidatos) {
                if (candidato.cargo == cargo && candidato.numero == escolha) {
                    candidatoEncontrado = true;
                    break;
                }
            }
            if (candidatoEncontrado) {
                votosDaSessao.push_back({cargo, escolha});
                cout << "Voto registrado para " << cargo << ".\n";
                break;
            }
            cout << "Numero invalido para este cargo. Tente novamente.\n";
        }
    }

    // Grava a cedula (sem identificador do eleitor) e depois marca o codigo como usado.
    if (!registrarVotos(votosDaSessao)) {
        cout << "Erro ao registrar os votos. Informe o mesario.\n";
        return;
    }
    eleitores[indiceEleitor].votou = true;
    if (!salvarEleitores(eleitores)) {
        cout << "ATENCAO: os votos foram gravados, mas nao foi possivel atualizar o cadastro. "
             << "O mesario deve verificar os arquivos antes de continuar.\n";
        return;
    }

    cout << "\nVOTACAO CONCLUIDA! Obrigado por participar.\n";
}

void consultarQuantidadeVotos(const Eleicao& eleicao) {
    if (!eleicao.configurada) {
        cout << "Configure uma eleicao primeiro.\n";
        return;
    }
    if (!autenticarMesario()) return;

    vector<Voto> votos = carregarVotos();
    cout << "\n=== QUANTIDADE DE VOTOS POR CARGO ===\n";
    for (const string& cargo : cargosAtivos(eleicao)) {
        int total = 0;
        for (const Voto& voto : votos) {
            if (voto.cargo == cargo) ++total;
        }
        cout << cargo << ": " << total << " voto(s) registrado(s).\n";
    }
}

void exibirResultados(const Eleicao& eleicao) {
    if (!eleicao.configurada) {
        cout << "Configure uma eleicao primeiro.\n";
        return;
    }
    if (!autenticarMesario()) return;

    vector<Candidato> candidatos = carregarCandidatos();
    vector<Voto> votos = carregarVotos();
    cout << "\n========================================\n";
    cout << " RESULTADO: " << eleicao.nome << "\n";
    cout << " Situacao: " << (eleicao.encerrada ? "ENCERRADA" : "PARCIAL - EM ANDAMENTO") << "\n";
    cout << "========================================\n";

    for (const string& cargo : cargosAtivos(eleicao)) {
        cout << "\n--- " << maiusculo(cargo) << " ---\n";
        int maiorNumeroVotos = -1;
        vector<string> lideres;
        int totalCargo = 0;
        int votosBrancos = 0;

        for (const Candidato& candidato : candidatos) {
            if (candidato.cargo != cargo) continue;
            int quantidade = 0;
            for (const Voto& voto : votos) {
                if (voto.cargo == cargo && voto.escolha == candidato.numero) ++quantidade;
            }
            totalCargo += quantidade;
            cout << candidato.numero << " - " << candidato.nome << ": " << quantidade << " voto(s)\n";
            if (quantidade > maiorNumeroVotos) {
                maiorNumeroVotos = quantidade;
                lideres.clear();
                lideres.push_back(candidato.nome);
            } else if (quantidade == maiorNumeroVotos) {
                lideres.push_back(candidato.nome);
            }
        }

        for (const Voto& voto : votos) {
            if (voto.cargo == cargo && voto.escolha == "BRANCO") ++votosBrancos;
        }
        totalCargo += votosBrancos;
        cout << "Votos em branco: " << votosBrancos << '\n';
        cout << "Total de votos para " << cargo << ": " << totalCargo << '\n';

        if (maiorNumeroVotos <= 0) {
            cout << "Resultado para candidatos: nenhum voto computado.\n";
        } else if (lideres.size() == 1) {
            cout << "Maior votacao: " << lideres.front() << " (" << maiorNumeroVotos << " voto(s)).\n";
        } else {
            cout << "Empate na maior votacao entre: ";
            for (size_t i = 0; i < lideres.size(); ++i) {
                cout << lideres[i] << (i + 1 < lideres.size() ? ", " : "");
            }
            cout << " (" << maiorNumeroVotos << " voto(s)).\n";
        }
    }
}

void encerrarVotacao(Eleicao& eleicao) {
    if (!eleicao.configurada) {
        cout << "Nao existe eleicao configurada.\n";
        return;
    }
    if (eleicao.encerrada) {
        cout << "Esta eleicao ja esta encerrada.\n";
        return;
    }
    if (!autenticarMesario()) return;

    cout << "Esta acao impede novos votos e novos cadastros nesta eleicao.\n";
    if (!confirmar("Deseja realmente encerrar a votacao")) {
        cout << "Encerramento cancelado.\n";
        return;
    }

    eleicao.encerrada = true;
    if (salvarEleicao(eleicao)) {
        cout << "VOTACAO ENCERRADA COM SUCESSO.\n";
        cout << "O mesario ja pode consultar o resultado final.\n";
    } else {
        eleicao.encerrada = false;
        cout << "Erro ao salvar o encerramento. A votacao continua aberta.\n";
    }
}

void exibirMenu(const Eleicao& eleicao) {
    cout << "\n\n============================================\n";
    cout << "          SISTEMA DE URNA ELETRONICA\n";
    cout << "============================================\n";
    if (eleicao.configurada) {
        cout << "Eleicao: " << eleicao.nome << '\n';
        cout << "Status: " << (eleicao.encerrada ? "ENCERRADA" : "ABERTA") << '\n';
    } else {
        cout << "Nenhuma eleicao configurada.\n";
    }
    cout << "--------------------------------------------\n";
    if (!eleicao.configurada) {
        cout << "1 - Configurar eleicao (mesario)\n";
        cout << "0 - Sair\n";
        cout << "--------------------------------------------\n";
        return;
    }
    cout << "1  - Cadastrar candidato (mesario)\n";
    cout << "2  - Exibir candidatos\n";
    cout << "3  - Cadastrar eleitor (mesario)\n";
    cout << "4  - Gerar codigo eleitoral (mesario)\n";
    cout << "5  - Listar eleitores e codigos (mesario)\n";
    cout << "6  - Ir a urna / votar\n";
    cout << "7  - Consultar quantidade de votos (mesario)\n";
    cout << "8  - Exibir resultado (mesario)\n";
    cout << "9  - Encerrar votacao (mesario)\n";
    cout << "0  - Sair do sistema\n";
    cout << "--------------------------------------------\n";
}

int main() {
    Eleicao eleicao;
    carregarEleicao(eleicao);

    cout << "Sistema de Urna Eletronica - simulacao educacional\n";
    cout << "Os dados serao salvos em arquivos TXT na pasta do programa.\n";

    string opcao;
    do {
        exibirMenu(eleicao);
        opcao = lerTexto("Escolha uma opcao: ");

        if (!eleicao.configurada) {
            if (opcao == "1") configurarEleicao(eleicao);
            else if (opcao == "0") cout << "Sistema encerrado.\n";
            else cout << "Opcao invalida. Configure a eleicao primeiro.\n";
            continue;
        }

        if (opcao == "1") cadastrarCandidato(eleicao);
        else if (opcao == "2") exibirCandidatos(eleicao);
        else if (opcao == "3") cadastrarEleitor(eleicao);
        else if (opcao == "4") gerarCodigoEleitor(eleicao);
        else if (opcao == "5") listarEleitores(eleicao);
        else if (opcao == "6") votarNaUrna(eleicao);
        else if (opcao == "7") consultarQuantidadeVotos(eleicao);
        else if (opcao == "8") exibirResultados(eleicao);
        else if (opcao == "9") encerrarVotacao(eleicao);
        else if (opcao == "0") cout << "Sistema encerrado. A eleicao e os dados foram preservados.\n";
        else cout << "Opcao invalida. Tente novamente.\n";

    } while (opcao != "0");

    return 0;
}

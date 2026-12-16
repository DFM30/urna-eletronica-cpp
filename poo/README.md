# Urna Eletronica — refatoracao orientada a objetos (C++17)

## 1. Objetivo

Este projeto reorganiza a simulacao de urna eletronica originalmente concentrada em um unico arquivo. A nova versao utiliza **Programacao Orientada a Objetos (POO)** e separa modelos, persistencia, autenticacao, utilitarios e controle da aplicacao.

O objetivo e didatico: estudar classes, objetos, encapsulamento, composicao, enumeracoes, responsabilidades e organizacao de um projeto C++ com varios arquivos.

> **Aviso:** este programa e uma simulacao educacional. Ele NAO e uma urna oficial, nao implementa requisitos legais ou tecnicos de um processo eleitoral real e nao deve ser utilizado para uma eleicao real. Os arquivos TXT podem ser alterados manualmente, a senha de demonstracao e obtida de uma variavel de ambiente e nao ha assinatura digital, criptografia, trilha de auditoria protegida ou garantia transacional.

## 2. O que o programa faz

- Configura uma eleicao com um nome e um ou mais cargos: Presidente, Governador, Prefeito e Intendente.
- Permite ao mesario cadastrar candidatos e eleitores.
- Gera um identificador interno para cada eleitor e, em uma etapa separada, gera um codigo eleitoral no formato `000-AA`.
- Permite que cada codigo seja utilizado uma vez.
- Registra, para cada cargo, o numero do candidato escolhido ou `BRANCO`.
- Mantem os dados cadastrais dos eleitores separados do arquivo de votos.
- Permite ao mesario consultar eleitores, quantidade de votos, resultados parciais/finais e encerrar a votacao.
- Preserva os dados em arquivos TXT entre execucoes.

Configure `URNA_DEMO_PASSWORD` com uma senha ficticia antes de executar (PowerShell: `$env:URNA_DEMO_PASSWORD = "senha-de-teste"`; Linux: `export URNA_DEMO_PASSWORD="senha-de-teste"`).

## 3. Estrutura de pastas

```text
UrnaPOO/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── modelos/
│   │   ├── Cargo.h
│   │   ├── Candidato.h
│   │   ├── Eleicao.h
│   │   ├── Eleitor.h
│   │   └── Voto.h
│   ├── persistencia/
│   │   └── RepositorioArquivos.h
│   ├── servicos/
│   │   ├── Autenticacao.h
│   │   └── SistemaUrna.h
│   └── util/
│       └── Utilitarios.h
└── src/
    ├── main.cpp
    ├── modelos/
    │   ├── Candidato.cpp
    │   ├── Eleicao.cpp
    │   ├── Eleitor.cpp
    │   └── Voto.cpp
    ├── persistencia/
    │   └── RepositorioArquivos.cpp
    ├── servicos/
    │   ├── Autenticacao.cpp
    │   └── SistemaUrna.cpp
    └── util/
        └── Utilitarios.cpp
```

### Para que servem `.h` e `.cpp`?

- **`.h` (arquivo de cabecalho):** declara a classe, seus atributos e os metodos que podem ser utilizados. Funciona como o contrato da classe.
- **`.cpp` (arquivo de implementacao):** contem o codigo que executa os metodos declarados no cabecalho.
- **`#include`:** permite que um arquivo conheca as declaracoes de outro. Os caminhos `modelos/...`, `servicos/...` etc. sao encontrados porque a pasta `include` e adicionada ao caminho de inclusao na compilacao.
- **Include guard (`#ifndef`, `#define`, `#endif`):** impede que o mesmo cabecalho seja processado mais de uma vez durante a compilacao.

## 4. Documentacao arquivo por arquivo

### 4.1 `include/modelos/Cargo.h`

Define `enum class Cargo`, com os quatro cargos que a aplicacao conhece.

- `Cargo::Presidente`, `Cargo::Governador`, `Cargo::Prefeito` e `Cargo::Intendente` sao valores simbolicos, nao textos digitados.
- `cargoParaTexto()` converte o valor do enum para o texto gravado no TXT e apresentado no terminal.
- `textoParaCargo()` faz a conversao inversa e informa se conseguiu reconhecer o texto.
- `todosOsCargosEmOrdem()` devolve a ordem padrao da votacao.

**Por que usar `enum class`?** Evita comparacoes espalhadas com textos e indices numericos. A escolha de um cargo retorna o proprio `Cargo`, corrigindo a associacao incorreta do Intendente que existia na logica antiga baseada em indices.

### 4.2 `include/modelos/Eleicao.h` e `src/modelos/Eleicao.cpp`

A classe `Eleicao` representa a eleicao configurada.

| Membro | Funcao |
|---|---|
| `nome_` | Guarda o nome da eleicao. |
| `cargosAtivos_` | Guarda os cargos habilitados, na ordem de votacao. |
| `encerrada_` | Informa se novos cadastros e votos estao bloqueados. |
| `getNome()` | Devolve o nome sem permitir alteracao direta. |
| `getCargosAtivos()` | Devolve a lista de cargos habilitados. |
| `estaEncerrada()` | Consulta o estado de encerramento. |
| `estaConfigurada()` | Retorna verdadeiro se houver nome e pelo menos um cargo. |
| `possuiCargo()` | Verifica se determinado cargo esta habilitado. |
| `definirNome()` / `definirCargos()` | Atualizam os dados da configuracao. |
| `encerrar()` / `reabrir()` | Alteram o estado da votacao. |

Os atributos terminados em `_` sao privados. Isso significa que outras classes nao podem alterar diretamente esses dados: devem utilizar os metodos publicos.

### 4.3 `include/modelos/Candidato.h` e `src/modelos/Candidato.cpp`

Representa um candidato. Armazena o cargo ao qual concorre, seu numero e seu nome.

- O construtor recebe os tres dados e inicializa o objeto.
- `getCargo()`, `getNumero()` e `getNome()` permitem consultar os dados.
- Os atributos sao privados para evitar alteracoes diretas feitas por outras partes do programa.

A verificacao de numero repetido nao fica dentro do modelo. Ela e feita por `SistemaUrna`, porque depende de comparar o candidato novo com toda a lista carregada do arquivo.

### 4.4 `include/modelos/Eleitor.h` e `src/modelos/Eleitor.cpp`

Representa um eleitor cadastrado.

| Atributo | Significado |
|---|---|
| `idInterno_` | Identificador administrativo, por exemplo `ELE000001`. |
| `nome_` | Nome informado no cadastro. |
| `codigo_` | Codigo de votacao no formato `000-AA`; inicialmente fica vazio. |
| `votou_` | Indica se o codigo ja foi utilizado. |

Metodos importantes:

- `possuiCodigo()` verifica se o eleitor ja recebeu um codigo.
- `definirCodigo()` associa o codigo gerado ao eleitor.
- `jaVotou()` consulta se o codigo ja foi utilizado.
- `marcarComoVotou()` altera o estado depois do registro dos votos.

A classe `Eleitor` nao contem uma lista de escolhas. A intencao e manter o cadastro separado do conteudo da cedula.

### 4.5 `include/modelos/Voto.h` e `src/modelos/Voto.cpp`

Representa uma escolha para um cargo. Possui somente:

- `cargo_`: cargo para o qual o voto foi feito.
- `escolha_`: numero do candidato ou o texto `BRANCO`.

Observe que nao existe `idInterno_`, `nomeEleitor` ou `codigoEleitoral` dentro de `Voto`. Essa decisao preserva a separacao que existia no programa original: o arquivo de votos nao registra diretamente qual eleitor fez cada escolha.

### 4.6 `include/persistencia/RepositorioArquivos.h` e `src/persistencia/RepositorioArquivos.cpp`

Esta classe e responsavel por conversar com o sistema de arquivos. Nenhuma outra classe precisa abrir diretamente `ifstream` ou `ofstream` para carregar e salvar os dados principais.

| Metodo | O que faz |
|---|---|
| `salvarEleicao()` | Reescreve `eleicao.txt` com o nome, cargos e situacao. |
| `carregarEleicao()` | Le `eleicao.txt`, reconstrui o objeto `Eleicao` e verifica se a configuracao e valida. |
| `carregarCandidatos()` | Le uma linha por candidato em `candidatos.txt`. |
| `adicionarCandidato()` | Acrescenta um candidato ao final do arquivo. |
| `carregarEleitores()` | Le os cadastros e reconstrui os objetos `Eleitor`. |
| `salvarEleitores()` | Reescreve a lista completa de eleitores com o estado atualizado. |
| `carregarVotos()` | Le as escolhas registradas em `votos.txt`. |
| `registrarVotos()` | Acrescenta a cedula da sessao ao arquivo de votos. |
| `prepararArquivosDeNovaEleicao()` | Limpa os arquivos de candidatos, eleitores e votos no inicio de uma nova eleicao. |

**Modos de abertura usados:**

- `std::ios::trunc`: cria o arquivo ou apaga seu conteudo anterior antes de escrever.
- `std::ios::app`: escreve no final, preservando as linhas anteriores.
- `std::ifstream`: abre para leitura.
- `std::ofstream`: abre para escrita.

**Formato dos dados:**

`eleicao.txt`:

```text
NOME=Eleicao de demonstracao
PRESIDENTE=1
GOVERNADOR=0
PREFEITO=1
INTENDENTE=0
ENCERRADA=0
```

`candidatos.txt` (uma linha por candidato):

```text
Prefeito|10|Nome de demonstracao
Prefeito|20|Outro nome
```

`eleitores.txt` (ID, nome, codigo, ja votou):

```text
ELE000001|Eleitor de demonstracao|123-AB|0
```

`votos.txt` (cargo e escolha; sem codigo de eleitor):

```text
Prefeito|10
Presidente|BRANCO
```

O separador de campos e `|`. Por isso, `Utilitarios::limparCampo()` substitui esse caractere por `/` nos nomes digitados.

### 4.7 `include/servicos/Autenticacao.h` e `src/servicos/Autenticacao.cpp`

A classe `Autenticacao` concentra a verificacao da senha do mesario.

- `validarSenha()` recebe uma senha e retorna `true` somente quando ela corresponde a senha configurada na classe.
- `SistemaUrna` pede a senha pela interface e consulta essa classe para decidir se libera a operacao.

A senha e lida da variavel de ambiente `URNA_DEMO_PASSWORD`; a autenticacao falha se ela estiver ausente ou vazia. Em um sistema real, nao se deve armazenar senha em texto puro no codigo-fonte.

### 4.8 `include/util/Utilitarios.h` e `src/util/Utilitarios.cpp`

Agrupa operacoes genericas que podem ser reaproveitadas:

- `trim()`: remove espacos e quebras de linha das extremidades.
- `paraMaiusculo()`: converte o texto para maiusculas, por exemplo para aceitar `b` e `B`.
- `limparCampo()`: remove espacos externos e protege o separador `|` dos TXT.
- `lerTexto()`: apresenta uma pergunta e captura uma linha digitada.
- `confirmar()`: repete a pergunta ate receber `S` ou `N`.
- `numeroValido()`: aceita numeros de candidato com um a cinco digitos.
- `codigoValido()`: valida o padrao de tres digitos, hifen e duas letras maiusculas.
- `gerarIdInterno()`: encontra o maior identificador `ELE` existente e gera o proximo.
- `gerarCodigoAleatorio()`: gera um codigo e verifica se ele ja existe entre os eleitores.

Os metodos sao `static` porque nao precisam guardar informacoes proprias entre uma chamada e outra.

### 4.9 `include/servicos/SistemaUrna.h` e `src/servicos/SistemaUrna.cpp`

E o controlador da aplicacao. A classe coordena os modelos, a autenticacao, os arquivos e a interacao com o usuario.

| Metodo | Responsabilidade |
|---|---|
| `executar()` | Carrega a eleicao salva e mantem o programa no menu ate a opcao de sair. |
| `exibirMenu()` | Mostra as opcoes disponiveis conforme exista ou nao uma eleicao configurada. |
| `autenticarMesario()` | Solicita a senha e delega a verificacao a `Autenticacao`. |
| `configurarEleicao()` | Recebe nome e cargos, valida a selecao e prepara os TXT. |
| `escolherCargo()` | Mostra os cargos ativos e devolve o cargo selecionado. |
| `cadastrarCandidato()` | Valida cargo, numero e nome antes de salvar o candidato. |
| `exibirCandidatos()` | Lista os candidatos agrupados por cargo. |
| `cadastrarEleitor()` | Cria o cadastro e gera o identificador interno. |
| `gerarCodigoEleitor()` | Localiza eleitor pendente e atribui codigo unico. |
| `listarEleitores()` | Exibe cadastros e situacao, exigindo senha do mesario. |
| `todosOsCargosTemCandidatos()` | Impede o inicio da votacao se algum cargo ativo nao tiver candidato. |
| `votarNaUrna()` | Valida codigo, coleta uma escolha para cada cargo e registra a sessao. |
| `consultarQuantidadeVotos()` | Conta os registros por cargo. |
| `exibirResultados()` | Conta votos por candidato, votos em branco, totais e empates. |
| `encerrarVotacao()` | Confirma e salva o encerramento, bloqueando novos votos e cadastros. |

A classe possui objetos de `Eleicao`, `RepositorioArquivos` e `Autenticacao`. Isso e um exemplo de **composicao**: o controlador utiliza outros objetos para cumprir seu trabalho, em vez de concentrar toda a implementacao em uma unica funcao gigante.

### 4.10 `src/main.cpp`

E o ponto inicial do programa. A funcao `main()` cria um objeto `SistemaUrna`, chama `executar()` e encerra com codigo `0`.

A funcao principal fica pequena porque a logica da aplicacao esta nas classes.

## 5. Como as classes trabalham juntas

Exemplo do fluxo de cadastro de candidato:

1. O usuario escolhe a opcao no menu.
2. `SistemaUrna::cadastrarCandidato()` pede a senha.
3. `SistemaUrna` consulta `Autenticacao::validarSenha()`.
4. O usuario escolhe um cargo que esteja ativo na eleicao.
5. O sistema valida o numero e verifica se ele ja existe naquele cargo.
6. Um objeto `Candidato` e criado.
7. `RepositorioArquivos::adicionarCandidato()` grava o objeto em `candidatos.txt`.

Exemplo do fluxo de votacao:

1. O sistema confirma que a eleicao esta aberta e que todos os cargos ativos possuem candidatos.
2. O eleitor informa o codigo eleitoral.
3. O cadastro e procurado em memoria, a partir de `eleitores.txt`.
4. O sistema rejeita codigo inexistente ou ja utilizado.
5. Para cada cargo ativo, o eleitor escolhe um numero ou voto em branco.
6. Os objetos `Voto` sao registrados em `votos.txt` sem o codigo do eleitor.
7. O cadastro do eleitor e atualizado para indicar que o codigo foi utilizado.

## 6. Conceitos de POO presentes

**Classe:** molde que declara atributos e metodos. Exemplos: `Eleitor`, `Candidato` e `Eleicao`.

**Objeto:** instancia criada a partir de uma classe. Exemplo: `Eleitor novoEleitor(...)`.

**Atributo:** dado mantido pelo objeto. Exemplo: `nome_` na classe `Candidato`.

**Metodo:** funcao pertencente a uma classe. Exemplo: `marcarComoVotou()`.

**Encapsulamento:** atributos privados e acesso controlado por metodos publicos. Ajuda a proteger o estado dos objetos.

**Composicao:** uma classe possui/usa objetos de outras classes. `SistemaUrna` utiliza `RepositorioArquivos` e `Autenticacao`.

**Abstracao:** cada classe apresenta uma interface de operacoes sem exigir que quem a utiliza conheca todos os detalhes internos. Por exemplo, `SistemaUrna` chama `salvarEleicao()` sem manipular diretamente o fluxo de arquivo.

**Separacao de responsabilidades:** modelos representam dados; repositorio cuida da persistencia; autenticacao verifica a senha; utilitarios oferecem funcoes comuns; sistema coordena os casos de uso.

Esta versao utiliza classes e encapsulamento, mas ainda nao usa heranca ou polimorfismo. Nao e necessario forcar esses recursos quando eles nao resolvem um problema real do projeto.

## 7. Compilacao

### Windows — MSYS2 UCRT64 / GCC

Abra o terminal UCRT64 do MSYS2 ou o terminal do VS Code configurado com o `g++` do MSYS2. Entre na pasta `UrnaPOO` e execute:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
  src/main.cpp \
  src/modelos/Eleicao.cpp \
  src/modelos/Candidato.cpp \
  src/modelos/Eleitor.cpp \
  src/modelos/Voto.cpp \
  src/persistencia/RepositorioArquivos.cpp \
  src/servicos/Autenticacao.cpp \
  src/servicos/SistemaUrna.cpp \
  src/util/Utilitarios.cpp \
  -o UrnaPOO.exe
```

Execute no PowerShell:

```powershell
.\UrnaPOO.exe
```

### Linux — GCC

O comando de compilacao e o mesmo, alterando o nome do executavel:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
  src/main.cpp \
  src/modelos/Eleicao.cpp \
  src/modelos/Candidato.cpp \
  src/modelos/Eleitor.cpp \
  src/modelos/Voto.cpp \
  src/persistencia/RepositorioArquivos.cpp \
  src/servicos/Autenticacao.cpp \
  src/servicos/SistemaUrna.cpp \
  src/util/Utilitarios.cpp \
  -o UrnaPOO
```

Execute:

```bash
./UrnaPOO
```

### Compilacao com CMake

Com CMake instalado:

```bash
cmake -S . -B build
cmake --build build
```

O executavel sera criado dentro da pasta `build` (o local exato depende do gerador e do sistema operacional).

## 8. Como testar manualmente

1. Compile e execute o programa.
2. Configure uma eleicao com pelo menos um cargo. Use a senha ficticia configurada na variavel de ambiente `URNA_DEMO_PASSWORD`.
3. Cadastre pelo menos um candidato para cada cargo escolhido na configuracao.
4. Cadastre um eleitor.
5. Gere o codigo eleitoral para o ID interno exibido no cadastro.
6. Escolha a opcao de votar e informe o codigo.
7. Registre um numero de candidato ou `B` em cada cargo.
8. Tente votar novamente com o mesmo codigo: o sistema deve recusar.
9. Consulte a quantidade de votos e os resultados com a senha do mesario.
10. Encerre a votacao e tente cadastrar ou votar novamente: as operacoes devem ser bloqueadas.
11. Feche e abra o programa novamente para verificar a persistencia dos dados.

Tambem teste uma eleicao que tenha somente Intendente. O cargo deve continuar sendo apresentado e processado como Intendente.

## 9. Compatibilidade com os arquivos anteriores

O formato de `eleicao.txt` foi mantido: `NOME`, os quatro cargos e `ENCERRADA`. Os formatos de `candidatos.txt`, `eleitores.txt` e `votos.txt` tambem permanecem compativeis com as linhas geradas pela versao original.

A classe de leitura ignora linhas malformadas ou cargos desconhecidos em vez de tentar transforma-los em registros validos. Antes de testar a nova versao com dados importantes, faca uma copia dos quatro arquivos TXT antigos.

## 10. Limites conhecidos e melhorias futuras

1. **Seguranca:** a verificacao e didatica e os codigos eleitorais sao guardados em texto puro. Isso serve apenas para exercicio.
2. **Integridade entre arquivos:** o registro dos votos e a atualizacao do cadastro do eleitor sao duas gravacoes separadas. Se a primeira funcionar e a segunda falhar, os arquivos podem ficar inconsistentes. Um banco de dados e transacoes seriam mais adequados.
3. **Concorrencia:** o projeto considera uma unica instancia do programa. Duas urnas usando os mesmos TXT ao mesmo tempo poderiam gerar conflitos.
4. **Voto nulo:** a versao original e esta refatoracao oferecem voto em branco (`B`), mas nao implementam uma opcao especifica de voto nulo.
5. **Auditoria:** nao ha historico protegido de alteracoes nem mecanismo para provar que os arquivos nao foram modificados.
6. **Interface:** toda interacao ocorre no terminal. Uma interface grafica pode ser adicionada depois sem precisar misturar a logica de persistencia com os widgets.
7. **Testes automatizados:** o proximo passo recomendado e criar testes unitarios para validacao de codigos, geracao de IDs, regras de cargo e contagem de resultados.

## 11. Resumo da arquitetura

```text
main.cpp
   |
   v
SistemaUrna  --------------------> Autenticacao
   |
   +-----------------------------> Utilitarios
   |
   +-----------------------------> RepositorioArquivos
   |                                  |
   |                                  +--> eleicao.txt
   |                                  +--> candidatos.txt
   |                                  +--> eleitores.txt
   |                                  +--> votos.txt
   |
   +--> Eleicao
   +--> Candidato
   +--> Eleitor
   +--> Voto
```

A direcao geral e: `main()` inicia o controlador; o controlador coordena os objetos; o repositorio le e grava os dados; os modelos representam as informacoes utilizadas pelo sistema.

## 12. Scripts de compilacao e verificacao desta versao

- `compilar_windows.bat`: compila o projeto no Windows quando o GCC (`g++`) esta disponivel no PATH. Pode ser usado com o ambiente MSYS2 UCRT64 configurado.
- `compilar_linux.sh`: compila o projeto no Linux. Execute `chmod +x compilar_linux.sh` se necessario e depois `./compilar_linux.sh`.

A versao entregue foi verificada com compilacao direta usando `g++ -std=c++17 -Wall -Wextra -Wpedantic` e tambem com CMake. Foi executado um fluxo de votacao com Prefeito e Intendente, consulta de resultado, tentativa de reutilizacao de codigo e encerramento da votacao. Os testes confirmaram que o codigo usado e recusado e que a urna bloqueia novas votacoes depois do encerramento.

## Nota de importacao
A senha fixa da versao original foi removida antes da publicacao. Os resultados de testes historicos acima pertencem a entrega original.

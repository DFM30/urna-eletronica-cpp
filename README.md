# Urna Eletrônica — C++

Simulador educacional de votação em terminal para estudo de algoritmos, estruturas de dados, persistência e programação orientada a objetos.

**Estado:** protótipo. A versão monolítica original foi recuperada, com uma alteração para retirar a senha fixa. A versão refatorada em POO ainda não foi importada.

## Funcionalidades
Configuração de eleição e cargos, cadastro de candidatos e eleitores, códigos de uso único, votação, apuração e encerramento. Persistência em TXT, com cadastro separado dos votos.

## Execução da versão monolítica
Requer compilador C++17. Em um terminal na raiz do repositório:

```sh
g++ -std=c++17 -Wall -Wextra src/urna_eletronica.cpp -o urna
```

Configure uma senha exclusivamente de demonstração antes de executar. Linux:

```sh
export URNA_DEMO_PASSWORD="senha-de-teste"
./urna
```

Windows PowerShell (com G++ instalado):

```powershell
g++ -std=c++17 -Wall -Wextra src/urna_eletronica.cpp -o urna.exe
$env:URNA_DEMO_PASSWORD = "senha-de-teste"
.\urna.exe
```

A adaptação publicada não foi recompilada ou testada nesta importação. Utilize apenas dados fictícios. Os arquivos de dados locais são excluídos do controle de versão por .gitignore.

## Limitações
Simulação didática, não homologada, inadequada para eleições reais ou vinculantes. Arquivos locais são alteráveis; não há trilha de auditoria protegida nem garantias criptográficas.

A refatoração planejada/realizada em uma versão separada organiza modelos de domínio, persistência, serviços e utilitários; seus fontes ainda precisam ser recuperados.

Autor: Davi Freire Machado.

# Urna Eletrônica — C++

Simulador educacional de votação em terminal, desenvolvido para estudar algoritmos, estruturas de dados, persistência e programação orientada a objetos.

**Estado:** protótipo educacional. Versões monolítica e refatorada em C++17 foram desenvolvidas; importação da versão refatorada ainda pendente.

## Funcionalidades
- Configuração de eleição, cargos e candidatos.
- Cadastro de eleitores e geração de códigos eleitorais de uso único.
- Registro de escolhas e votos em branco.
- Consulta de resultados e encerramento da votação.
- Persistência local em arquivos de texto, separando cadastro e votos.

## Arquitetura da refatoração
Modelos de domínio, serviços de autenticação e controle, repositório de arquivos e utilitários. Compilação prevista por CMake ou G++ com C++17.

## Segurança e limitações
Simulação didática, não homologada. Não deve ser utilizada em eleições reais. Arquivos locais são alteráveis, e não há trilha de auditoria protegida nem garantias criptográficas. Credenciais de demonstração devem ser removidas antes da publicação de qualquer fonte.

Autor: Davi Freire Machado.

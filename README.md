# Urna Eletrônica — C++

Simulador educacional de votação, sem homologação e inadequado para eleições reais. Projetos em C++17 com persistência local em TXT.

## Versões
- [Versão monolítica](src/urna_eletronica.cpp) — compile com `g++ -std=c++17 src/urna_eletronica.cpp -o urna`.
- [Versão refatorada em POO](poo/README.md) — modelos, serviços, persistência, utilitários e CMake.

Configure uma senha de demonstração pela variável `URNA_DEMO_PASSWORD` antes de executar. As senhas fixas das versões originais foram retiradas. Use somente dados fictícios. A versão POO não oferece autenticação ou auditoria adequadas a sistemas reais.

Autor: Davi Freire Machado.

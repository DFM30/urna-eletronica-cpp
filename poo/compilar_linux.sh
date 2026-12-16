#!/usr/bin/env bash
# Compila a UrnaPOO com GCC e C++17.
set -e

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

echo "Compilacao concluida. Execute ./UrnaPOO"

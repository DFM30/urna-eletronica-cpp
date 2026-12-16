cmake_minimum_required(VERSION 3.16)
project(UrnaPOO LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(UrnaPOO
    src/main.cpp
    src/modelos/Eleicao.cpp
    src/modelos/Candidato.cpp
    src/modelos/Eleitor.cpp
    src/modelos/Voto.cpp
    src/persistencia/RepositorioArquivos.cpp
    src/servicos/Autenticacao.cpp
    src/servicos/SistemaUrna.cpp
    src/util/Utilitarios.cpp
)

target_include_directories(UrnaPOO PRIVATE include)

if(MSVC)
    target_compile_options(UrnaPOO PRIVATE /W4)
else()
    target_compile_options(UrnaPOO PRIVATE -Wall -Wextra -Wpedantic)
endif()

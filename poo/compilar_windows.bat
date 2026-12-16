@echo off
REM Compila a UrnaPOO com GCC (MSYS2 UCRT64 ou MinGW-w64) e C++17.

g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude ^
  src/main.cpp ^
  src/modelos/Eleicao.cpp ^
  src/modelos/Candidato.cpp ^
  src/modelos/Eleitor.cpp ^
  src/modelos/Voto.cpp ^
  src/persistencia/RepositorioArquivos.cpp ^
  src/servicos/Autenticacao.cpp ^
  src/servicos/SistemaUrna.cpp ^
  src/util/Utilitarios.cpp ^
  -o UrnaPOO.exe

if errorlevel 1 (
    echo.
    echo Falha na compilacao. Confira se o g++ esta instalado e no PATH.
    pause
    exit /b 1
)

echo.
echo Compilacao concluida. Execute UrnaPOO.exe.
pause

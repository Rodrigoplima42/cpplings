// Exercício 24: = ou ==
//
// Um = guarda um valor. Dois == comparam.
//
// Trocar um pelo outro dentro de um if é um erro clássico, porque o C++
// aceita: ele guarda o valor e usa esse valor como condição. O que salva é o
// aviso do compilador.

#include <string>

#include "teste.hpp"

int main() {
    int vidas = 3;
    std::string situacao = "jogando";

    if (vidas == 0) {
        situacao = "fim de jogo";
    }

    teste::igual("vidas", vidas, 3);
    teste::igual("situacao", situacao, "jogando");
}

// Exercício 36: Parâmetros
//
// Parâmetros são os valores que a função recebe. Cada um precisa ter tipo e
// nome, como em uma declaração de variável.

#include "teste.hpp"

int dobro(int numero) {
    return numero * 2;
}

int main() {
    teste::igual("dobro(4)", dobro(4), 8);
    teste::igual("dobro(-3)", dobro(-3), -6);
}

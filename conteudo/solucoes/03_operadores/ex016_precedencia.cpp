// Exercício 16: Ordem das contas
//
// Multiplicação e divisão vêm antes de soma e subtração, como na matemática.
// Parênteses mudam a ordem.
//
// A média de 8 e 6 é 7.

#include "teste.hpp"

int main() {
    double media = (8.0 + 6.0) / 2;

    teste::igual("media", media, 7.0);
}

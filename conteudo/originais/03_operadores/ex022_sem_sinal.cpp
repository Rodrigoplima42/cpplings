// Exercício 22: Números sem sinal
//
// Um unsigned int não guarda números negativos. Se a conta passar para baixo
// de zero, ele dá a volta e vira um número enorme.
//
// Para valores que podem ficar negativos, use int.

#include "teste.hpp"

int main() {
    unsigned int saldo = 30;
    unsigned int compra = 50;

    saldo = saldo - compra;

    teste::igual("saldo", saldo, -20);
}

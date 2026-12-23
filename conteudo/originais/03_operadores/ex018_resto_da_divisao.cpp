// Exercício 18: Resto da divisão
//
// O operador % dá o resto de uma divisão inteira: 7 % 3 é 1.
//
// Um número é par quando o resto da divisão dele por 2 é zero.

#include "teste.hpp"

int main() {
    int numero = 10;

    bool par = numero / 2 == 0;

    teste::igual("par", par, true);
}

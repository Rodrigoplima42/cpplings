// Exercício 10: Constantes
//
// Com const antes do tipo, a variável recebe um valor ao nascer e nunca mais
// muda. É uma proteção: se alguém tentar mudar, o programa nem compila.
//
// O valor certo é 3.14159. Mantenha o const.

#include "teste.hpp"

int main() {
    const double PI = 3.14;
    PI = 3.14159;

    teste::igual("PI", PI, 3.14159);
}

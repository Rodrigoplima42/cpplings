// Exercício 13: Criando com chaves
//
// Também dá para dar o valor inicial entre chaves:
//   int pessoas{3};
//
// A diferença é que as chaves são rigorosas: se o valor não couber no tipo,
// o programa não compila, em vez de perder um pedaço em silêncio.

#include "teste.hpp"

int main() {
    int pessoas{3};
    double altura{1.75};

    teste::igual("pessoas", pessoas, 3);
    teste::igual("altura", altura, 1.75);
}

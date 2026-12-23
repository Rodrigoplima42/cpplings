// Exercício 94: Uma função para vários tipos
//
// Um template é um molde. O compilador cria uma versão da função para cada
// tipo que você usar, com T no lugar do tipo:
//   template <typename T>
//   T primeiro(T a, T b) { return a; }
//
// Do jeito que está, maior só serve para int.

#include <string>

#include "teste.hpp"

template <typename T>
T maior(T a, T b) {
    return a > b ? a : b;
}

int main() {
    std::string a = "abelha";
    std::string z = "zebra";

    teste::igual("com int", maior(3, 8), 8);
    teste::igual("com double", maior(2.75, 2.5), 2.75);
    teste::igual("com texto", maior(a, z), "zebra");
}

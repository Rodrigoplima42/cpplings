// Exercício 56: Parênteses ou chaves
//
// Ao criar um vector, os dois querem dizer coisas diferentes:
//   std::vector<int> a(3, 9);  três itens valendo 9: {9, 9, 9}
//   std::vector<int> b{3, 9};  exatamente estes itens: {3, 9}
//
// O placar precisa de quatro zeros.

#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> placar(4, 0);

    teste::igual("placar", placar, std::vector<int>{0, 0, 0, 0});
}

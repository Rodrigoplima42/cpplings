// Exercício 58: Copiando um vector
//
// Em C++, o = copia o vector inteiro, com todos os itens. Mexer na cópia não
// afeta o original.
//
// Com o &, nada é copiado: é só outro nome para o mesmo vector.

#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> original = {1, 2, 3};
    std::vector<int>& copia = original;
    copia.push_back(4);

    teste::igual("copia", copia, std::vector<int>{1, 2, 3, 4});
    teste::igual("original", original, std::vector<int>{1, 2, 3});
}

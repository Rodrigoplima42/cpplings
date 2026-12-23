// Exercício 89: Sem repetição
//
// Um std::set guarda cada valor uma vez só, e sempre em ordem. Como a posição
// não é escolha sua, não existe push_back: o método é insert.

#include <set>
#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> sorteados = {7, 3, 7, 9, 3};
    std::set<int> unicos;

    for (int numero : sorteados) {
        unicos.push_back(numero);
    }

    teste::igual("unicos", unicos, std::set<int>{3, 7, 9});
}

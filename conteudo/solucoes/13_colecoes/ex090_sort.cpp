// Exercício 90: Ordenando
//
// std::sort, de <algorithm>, ordena um pedaço de uma lista. Você diz onde ele
// começa e onde termina. Para a lista toda, são lista.begin() e lista.end().
//
// Muitas funções da biblioteca funcionam assim, com um começo e um fim.

#include <algorithm>
#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> notas = {8, 3, 10, 5};

    std::sort(notas.begin(), notas.end());

    teste::igual("notas", notas, std::vector<int>{3, 5, 8, 10});
}

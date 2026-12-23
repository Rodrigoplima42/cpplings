// Exercício 98: Funções sem nome
//
// Uma lambda é uma função criada no meio do código:
//   [](int n) { return n * 2; }
//
// Ela não enxerga as variáveis em volta. As que ela precisar usar vão entre
// os colchetes: [x] leva uma cópia, e [&x] leva uma referência.

#include <algorithm>
#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> notas = {4, 9, 6, 8};
    int minimo = 6;

    // count_if conta os itens para os quais a lambda devolve true.
    int aprovados = std::count_if(notas.begin(), notas.end(),
                                  [minimo](int nota) { return nota >= minimo; });

    teste::igual("aprovados", aprovados, 3);
}

// Exercício 99: Algoritmos prontos
//
// A biblioteca traz muitos laços prontos. std::accumulate, de <numeric>, soma
// os itens a partir de um valor inicial, o último argumento.
//
// Cuidado: o tipo desse valor inicial é o tipo da soma inteira.

#include <numeric>
#include <vector>

#include "teste.hpp"

int main() {
    std::vector<double> precos = {1.5, 2.5, 3.5};

    double total = std::accumulate(precos.begin(), precos.end(), 0.0);

    teste::igual("total", total, 7.5);
}

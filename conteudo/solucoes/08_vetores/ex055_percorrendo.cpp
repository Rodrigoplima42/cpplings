// Exercício 55: Percorrendo um vector
//
// Este for passa por todos os itens, um por vez:
//   for (int item : lista)
//
// Assim, item é uma cópia. Para mudar os itens de verdade, faça dele uma
// referência, como nos parâmetros de função.

#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> precos = {10, 20, 30};

    for (int& preco : precos) {
        preco = preco * 2;
    }

    teste::igual("precos", precos, std::vector<int>{20, 40, 60});
}

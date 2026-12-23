// Exercício 96: Tratando erros
//
// Quando algo dá errado, uma função pode lançar uma exceção. Se ninguém a
// tratar, o programa morre.
//   try {
//       ...  // o que pode dar errado
//   } catch (const std::out_of_range& erro) {
//       ...  // o que fazer nesse caso
//   }
//
// at lança std::out_of_range, de <stdexcept>, quando a posição não existe.
// Nesse caso, devolva -1.

#include <stdexcept>
#include <vector>

#include "teste.hpp"

int item_ou_menos_um(const std::vector<int>& lista, int posicao) {
    try {
        return lista.at(posicao);
    } catch (const std::out_of_range& erro) {
        return -1;
    }
}

int main() {
    std::vector<int> lista = {10, 20};

    teste::igual("posição 1", item_ou_menos_um(lista, 1), 20);
    teste::igual("posição 9", item_ou_menos_um(lista, 9), -1);
}

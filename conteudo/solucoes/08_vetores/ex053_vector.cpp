// Exercício 53: Tamanho que cresce
//
// O std::vector é a lista mais usada em C++: ele cresce conforme a
// necessidade. push_back acrescenta um item no fim.
//
// Escrever em notas[0] só funciona se a posição 0 já existir. Em um vector
// recém-criado, não existe nenhuma.

#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> notas;
    notas.push_back(7);
    notas.push_back(9);

    teste::igual("notas", notas, std::vector<int>{7, 9});
}

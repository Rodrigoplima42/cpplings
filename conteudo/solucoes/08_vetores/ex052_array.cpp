// Exercício 52: Tamanho fixo
//
// Um std::array guarda vários valores do mesmo tipo. A quantidade faz parte
// do tipo e nunca muda:
//   std::array<tipo, quantidade> nome = {valores};

#include <array>

#include "teste.hpp"

int main() {
    std::array<int, 4> notas = {7, 8, 9, 10};

    teste::igual("notas.size()", notas.size(), 4);
    teste::igual("notas[3]", notas[3], 10);
}

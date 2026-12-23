// Exercício 46: Mudando um texto
//
// Em C++, um std::string pode ser alterado: dá para trocar um caractere com
// palavra[i] = 'x' e acrescentar no fim com +=.
//
// Cada posição guarda um char.

#include <string>

#include "teste.hpp"

int main() {
    std::string palavra = "pato";

    palavra[0] = "g";
    palavra += "s";

    teste::igual("palavra", palavra, "gatos");
}

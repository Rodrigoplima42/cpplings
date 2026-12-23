// Exercício 33: Acumulando
//
// Para juntar valores em um laço, uma variável criada antes dele vai
// guardando o resultado parcial.
//
// O produto de 1 a 5 é 1 x 2 x 3 x 4 x 5 = 120.

#include "teste.hpp"

int main() {
    int produto = 1;

    for (int i = 1; i <= 5; i++) {
        produto *= i;
    }

    teste::igual("produto", produto, 120);
}

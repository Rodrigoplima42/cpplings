// Exercício 62: Apontando para nada
//
// nullptr é o ponteiro que não aponta para lugar nenhum. Usar * nele derruba
// o programa, então confira antes.
//
// Faça a função devolver 0 quando não houver valor.

#include "teste.hpp"

int valor_ou_zero(const int* ponteiro) {
    if (ponteiro == nullptr) {
        return 0;
    }
    return *ponteiro;
}

int main() {
    int moedas = 7;

    teste::igual("com valor", valor_ou_zero(&moedas), 7);
    teste::igual("sem valor", valor_ou_zero(nullptr), 0);
}

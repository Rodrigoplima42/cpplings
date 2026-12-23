// Exercício 64: Pediu, devolva
//
// Variáveis comuns somem sozinhas no fim do bloco. O que você cria com new
// fica na memória até alguém usar delete. Se ninguém usar, a memória vaza:
// continua ocupada sem servir para nada.
//
// Um programa com vazamento parece funcionar, mas o cpplings confere no fim.

#include "teste.hpp"

int main() {
    int* numero = new int(42);

    teste::igual("*numero", *numero, 42);

    delete numero;
}

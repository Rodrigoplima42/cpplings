// Exercício 37: Devolvendo um valor
//
// O tipo antes do nome da função é o do valor que ela devolve com return.
// Todos os caminhos precisam chegar a um return.
//
// Para o g++, esquecer um deles é só um aviso, mas o programa pode devolver
// lixo ou cair.

#include "teste.hpp"

int maior(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int main() {
    teste::igual("maior(7, 3)", maior(7, 3), 7);
    teste::igual("maior(2, 9)", maior(2, 9), 9);
}

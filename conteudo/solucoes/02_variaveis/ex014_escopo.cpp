// Exercício 14: Onde a variável existe
//
// Uma variável só existe dentro das chaves { } em que nasceu. Quando elas
// fecham, ela some.

#include "teste.hpp"

int main() {
    int total = 0;
    {
        total = 40 + 2;
    }

    teste::igual("total", total, 42);
}

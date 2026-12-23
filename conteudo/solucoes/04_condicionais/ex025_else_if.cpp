// Exercício 25: Senão, se
//
// Em uma sequência de if e else if, o C++ para na primeira condição
// verdadeira. Por isso, a ordem importa.
//
//   90 ou mais: A
//   70 ou mais: B
//   o resto: C

#include "teste.hpp"

int main() {
    int nota = 95;
    char conceito = '?';

    if (nota >= 90) {
        conceito = 'A';
    } else if (nota >= 70) {
        conceito = 'B';
    } else {
        conceito = 'C';
    }

    teste::igual("conceito", conceito, 'A');
}

// Exercício 41: A cópia e o original
//
// Normalmente, a função recebe uma cópia do valor. O que ela fizer com a
// cópia não afeta quem chamou.
//
// Com & depois do tipo, ela recebe uma referência: o parâmetro passa a ser
// outro nome para a própria variável de quem chamou.

#include "teste.hpp"

void dobrar(int& numero) {
    numero = numero * 2;
}

int main() {
    int pontos = 21;
    dobrar(pontos);

    teste::igual("pontos", pontos, 42);
}

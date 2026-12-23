// Exercício 61: Ponteiros
//
// Um ponteiro guarda o endereço de outra variável, ou seja, onde ela está na
// memória.
//   int* p = &x;  p guarda o endereço de x
//   *p            o valor que está nesse endereço
//
// Mude vida usando só o ponteiro.

#include "teste.hpp"

int main() {
    int vida = 100;
    int* ponteiro = &vida;
    *ponteiro = 80;

    teste::igual("vida", vida, 80);
}

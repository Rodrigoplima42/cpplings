// Exercício 31: Pelo menos uma vez
//
// O while confere a condição antes de entrar, então pode não rodar nenhuma
// vez. O do while confere depois, e roda pelo menos uma:
//   do {
//       ...
//   } while (condição);
//
// Este código conta os algarismos de um número. O número 0 tem um algarismo,
// mas ele responde zero.

#include "teste.hpp"

int main() {
    int numero = 0;
    int algarismos = 0;

    do {
        algarismos++;
        numero = numero / 10;
    } while (numero > 0);

    teste::igual("algarismos", algarismos, 1);
}

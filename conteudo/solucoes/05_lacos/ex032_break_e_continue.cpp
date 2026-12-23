// Exercício 32: Parar ou pular
//
// Dentro de um laço:
//   break     sai do laço de vez
//   continue  pula para a próxima volta
//
// Este laço deveria pular o 3 e parar ao chegar no 6.
//
// Saída esperada:
//   1
//   2
//   4
//   5

#include <iostream>

int main() {
    for (int i = 1; i <= 10; i++) {
        if (i == 3) {
            continue;
        }
        if (i == 6) {
            break;
        }
        std::cout << i << "\n";
    }
}

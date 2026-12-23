// Exercício 34: Um laço dentro do outro
//
// Para cada volta do laço de fora, o de dentro roda inteiro.
//
// Saída esperada:
//   *
//   **
//   ***

#include <iostream>

int main() {
    for (int linha = 1; linha <= 3; linha++) {
        for (int coluna = 1; coluna <= linha; coluna++) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
}

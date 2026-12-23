// Exercício 30: Repetindo com while
//
// O while repete enquanto a condição for verdadeira. Alguma coisa dentro
// dele precisa mudar, ou ele nunca para.
//
// Saída esperada:
//   3
//   2
//   1
//   Já!

#include <iostream>

int main() {
    int contagem = 3;

    while (contagem > 0) {
        std::cout << contagem << "\n";
        contagem--;
    }
    std::cout << "Já!\n";
}

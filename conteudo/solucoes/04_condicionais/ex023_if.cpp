// Exercício 23: Se
//
// O if só executa o bloco quando a condição é verdadeira. A condição vai
// sempre entre parênteses.
//
// Saída esperada:
//   Está quente!

#include <iostream>

int main() {
    int temperatura = 35;

    if (temperatura > 30) {
        std::cout << "Está quente!\n";
    }
}

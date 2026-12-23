// Exercício 57: Achando o maior
//
// Para achar o maior valor, guarde o maior visto até agora e compare com
// cada item.
//
// Funciona com números positivos, mas estas temperaturas são todas negativas.

#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> temperaturas = {-8, -3, -12};

    int maior = temperaturas[0];
    for (int temperatura : temperaturas) {
        if (temperatura > maior) {
            maior = temperatura;
        }
    }

    teste::igual("maior", maior, -3);
}

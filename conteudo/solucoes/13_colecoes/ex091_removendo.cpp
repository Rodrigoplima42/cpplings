// Exercício 91: Removendo enquanto percorre
//
// erase tira um item, e todos os seguintes andam uma posição para trás. Se o
// laço avançar logo depois, ele pula o item que ocupou o lugar vago.
//
// Tire todos os números pares.

#include <vector>

#include "teste.hpp"

int main() {
    std::vector<int> numeros = {1, 2, 4, 5, 6};

    for (int i = 0; i < numeros.size();) {
        if (numeros[i] % 2 == 0) {
            numeros.erase(numeros.begin() + i);
        } else {
            i++;
        }
    }

    teste::igual("numeros", numeros, std::vector<int>{1, 5});
}

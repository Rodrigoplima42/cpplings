// Exercício 8: Números decimais
//
// Um int só guarda inteiros. Se você puser um número com casas decimais
// nele, o C++ joga fora o que vem depois do ponto, sem reclamar.
//
// Para números decimais, use double. Em código, a vírgula é um ponto.

#include "teste.hpp"

int main() {
    double preco = 19.90;

    teste::igual("preco", preco, 19.90);
}

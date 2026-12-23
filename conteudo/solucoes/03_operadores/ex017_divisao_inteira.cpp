// Exercício 17: Divisão inteira
//
// Quando os dois lados da divisão são inteiros, o resultado também é: o que
// vem depois do ponto é jogado fora.
//
// Basta um dos lados ser double para a conta sair completa. Para converter
// uma variável só naquela conta, use static_cast:
//   static_cast<double>(variavel)

#include "teste.hpp"

int main() {
    int pontos = 7;
    int partidas = 2;

    double media = static_cast<double>(pontos) / partidas;

    teste::igual("media", media, 3.5);
}

// Exercício 50: Lendo o que foi digitado
//
// O std::cin lê do teclado. As setas mostram para onde o valor vai: no cout,
// elas apontam para a tela; no cin, apontam para a variável.
//
// Cada >> lê uma palavra ou um número. Aqui, o cpplings digita por você.
//
// Entrada do programa:
//   Ana 20
//
// Saída esperada:
//   Ana faz 21 no ano que vem

#include <iostream>
#include <string>

int main() {
    std::string nome;
    int idade = 0;
    std::cin >> nome >> idade;

    std::cout << nome << " faz " << idade + 1 << " no ano que vem\n";
}

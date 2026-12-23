// Exercício 4: Quebra de linha
//
// O std::cout imprime vários valores em sequência, separados por <<.
// Ele não pula de linha sozinho: é o \n dentro do texto que faz isso.
//
// Saída esperada:
//   Idade: 20
//   Cidade: Recife

#include <iostream>

int main() {
    std::cout << "Idade: " << 20 << "\n";
    std::cout << "Cidade: " << "Recife" << "\n";
}

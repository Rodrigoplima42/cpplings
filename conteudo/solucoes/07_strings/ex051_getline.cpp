// Exercício 51: Lendo a linha inteira
//
// O >> para no primeiro espaço. Para ler a linha toda, use
//   std::getline(std::cin, variavel);
//
// Entrada do programa:
//   Maria Clara Souza
//
// Saída esperada:
//   Bem-vinda, Maria Clara Souza!

#include <iostream>
#include <string>

int main() {
    std::string nome;
    std::getline(std::cin, nome);

    std::cout << "Bem-vinda, " << nome << "!\n";
}

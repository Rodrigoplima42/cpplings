// Exercício 35: Quem vem primeiro
//
// Uma função é um pedaço de código com nome. void quer dizer que ela não
// devolve nada.
//
// O compilador lê o arquivo de cima para baixo e só conhece o que já
// passou. No main, ele ainda não viu saudar.
//
// Saída esperada:
//   Olá!

#include <iostream>

int main() {
    saudar();
}

void saudar() {
    std::cout << "Olá!\n";
}

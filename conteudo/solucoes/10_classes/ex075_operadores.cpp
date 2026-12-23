// Exercício 75: Ensinando o + a somar
//
// Dá para dizer o que um operador faz com o seu tipo. É uma função com um
// nome especial:
//   Tipo operator-(const Tipo& a, const Tipo& b) { ... }
//
// Ensine o + a somar dois pontos: x com x, y com y.

#include "teste.hpp"

struct Ponto {
    int x = 0;
    int y = 0;
};

Ponto operator+(const Ponto& a, const Ponto& b) {
    return Ponto{a.x + b.x, a.y + b.y};
}

int main() {
    Ponto a{1, 2};
    Ponto b{10, 20};
    Ponto soma = a + b;

    teste::igual("soma.x", soma.x, 11);
    teste::igual("soma.y", soma.y, 22);
}

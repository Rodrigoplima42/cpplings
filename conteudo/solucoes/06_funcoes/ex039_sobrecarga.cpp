// Exercício 39: Mesmo nome, outros parâmetros
//
// Duas funções podem ter o mesmo nome se receberem parâmetros diferentes. O
// C++ escolhe qual chamar pelos valores que você passa.

#include "teste.hpp"

int area(int lado) {
    return lado * lado;
}

int area(int largura, int altura) {
    return largura * altura;
}

int main() {
    teste::igual("area(5)", area(5), 25);
    teste::igual("area(3, 4)", area(3, 4), 12);
}

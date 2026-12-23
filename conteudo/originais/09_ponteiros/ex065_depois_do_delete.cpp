// Exercício 65: Tarde demais
//
// Depois do delete, o ponteiro continua guardando o endereço, mas aquela
// memória não é mais sua. Usá-la é um dos erros mais perigosos de C++: às
// vezes o valor antigo ainda está lá, e o problema passa despercebido.

#include "teste.hpp"

int main() {
    int* nota = new int(9);

    delete nota;
    teste::igual("*nota", *nota, 9);
}

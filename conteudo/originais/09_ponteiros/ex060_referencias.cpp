// Exercício 60: Outro nome para a mesma coisa
//
// Uma referência é um apelido para uma variável que já existe. Ela precisa
// saber de quem é apelido no momento em que nasce, e nunca troca de dono.

#include "teste.hpp"

int main() {
    int pontos = 10;
    int& apelido;
    apelido = pontos;
    apelido += 5;

    teste::igual("pontos", pontos, 15);
}

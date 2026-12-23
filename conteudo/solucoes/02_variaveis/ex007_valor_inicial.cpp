// Exercício 7: Valor inicial
//
// Uma variável int criada sem valor não começa em zero: ela contém lixo, o
// que já estava naquele pedaço da memória.
//
// Para o g++ isso é só um aviso, e o programa rodaria com um resultado
// qualquer. Aqui no cpplings, os avisos importantes também reprovam.

#include "teste.hpp"

int main() {
    int pontos = 0;
    pontos = pontos + 10;

    teste::igual("pontos", pontos, 10);
}

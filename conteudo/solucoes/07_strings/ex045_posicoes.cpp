// Exercício 45: Letra por letra
//
// palavra[i] é o caractere na posição i. As posições começam em 0, e a
// quantidade de caracteres é palavra.size(). Qual é a última posição?
//
// Atenção: letras com acento ocupam mais de uma posição.

#include <string>

#include "teste.hpp"

int main() {
    std::string palavra = "gato";

    char primeira = palavra[0];
    char ultima = palavra[palavra.size() - 1];

    teste::igual("primeira", primeira, 'g');
    teste::igual("ultima", ultima, 'o');
}

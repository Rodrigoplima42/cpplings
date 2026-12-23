// Exercício 12: Letras e verdadeiro ou falso
//
// Mais dois tipos:
//   char  um único caractere, entre aspas simples: 'x'
//   bool  true ou false, sem aspas
//
// Aspas duplas são sempre para textos, mesmo que tenham uma letra só.

#include "teste.hpp"

int main() {
    char conceito = "A";
    bool aprovado = verdadeiro;

    teste::igual("conceito", conceito, 'A');
    teste::igual("aprovado", aprovado, true);
}

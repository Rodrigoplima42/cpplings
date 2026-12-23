// Exercício 27: Escolhendo um valor
//
// O operador ternário escolhe entre dois valores:
//   condição ? valor se verdadeira : valor se falsa

#include <string>

#include "teste.hpp"

int main() {
    int idade = 20;

    std::string grupo = idade >= 18 : "adulto" ? "menor";

    teste::igual("grupo", grupo, "adulto");
}

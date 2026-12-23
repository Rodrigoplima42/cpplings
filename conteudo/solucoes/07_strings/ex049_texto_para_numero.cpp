// Exercício 49: De texto para número
//
// "42" entre aspas é um texto, e não um número. Para converter:
//   std::stoi(texto)        de texto para int
//   std::stod(texto)        de texto para double
//   std::to_string(numero)  de número para texto

#include <string>

#include "teste.hpp"

int main() {
    std::string digitado = "42";
    int idade = std::stoi(digitado);

    teste::igual("idade + 1", idade + 1, 43);
    teste::igual("mensagem", "Tem " + std::to_string(idade) + " anos", "Tem 42 anos");
}

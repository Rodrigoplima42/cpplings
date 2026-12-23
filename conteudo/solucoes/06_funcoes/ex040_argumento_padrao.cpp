// Exercício 40: Valor padrão
//
// Um parâmetro pode ter um valor padrão, usado quando ninguém passa outro:
//   int potencia(int base, int expoente = 2)
//
// Quem tem valor padrão fica sempre no fim da lista.

#include <string>

#include "teste.hpp"

std::string saudar(std::string nome, std::string saudacao = "Olá") {
    return saudacao + ", " + nome + "!";
}

int main() {
    teste::igual("com dois argumentos", saudar("Ana", "Bom dia"), "Bom dia, Ana!");
    teste::igual("com um argumento", saudar("Ana"), "Olá, Ana!");
}

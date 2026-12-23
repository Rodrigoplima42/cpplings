// Exercício 44: Juntando textos
//
// O + junta dois std::string, ou um std::string e um texto entre aspas.
//
// Só não junta dois textos entre aspas: eles são de um tipo mais antigo,
// herdado do C, que não sabe somar. Para transformar um deles em
// std::string, escreva std::string("texto").

#include <string>

#include "teste.hpp"

int main() {
    std::string sobrenome = "Souza";
    std::string completo = std::string("Ana") + " " + sobrenome;

    teste::igual("completo", completo, "Ana Souza");
}

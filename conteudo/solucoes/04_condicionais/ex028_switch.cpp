// Exercício 28: switch
//
// O switch pula direto para o case com aquele valor. E continua descendo
// pelos próximos, até achar um break.

#include <string>

#include "teste.hpp"

int main() {
    int dia = 6;
    std::string nome;

    switch (dia) {
        case 6:
            nome = "sábado";
            break;
        case 7:
            nome = "domingo";
            break;
        default:
            nome = "dia útil";
    }

    teste::igual("nome", nome, "sábado");
}

// Exercício 47: Um pedaço do texto
//
// texto.substr(posição, quantidade) copia um pedaço do texto. O segundo
// número é quantos caracteres copiar, e não onde terminar.

#include <string>

#include "teste.hpp"

int main() {
    std::string data = "25/12/2026";

    std::string dia = data.substr(0, 2);
    std::string mes = data.substr(3, 5);

    teste::igual("dia", dia, "25");
    teste::igual("mes", mes, "12");
}

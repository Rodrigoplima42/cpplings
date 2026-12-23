// Exercício 93: Uma lista de opções
//
// Um enum class cria um tipo que só aceita alguns valores, sempre escritos
// com o nome do tipo: Sinal::Verde.
//
// Um switch sobre ele tem uma vantagem: o compilador avisa quando você
// esquece uma das opções.

#include <string>

#include "teste.hpp"

enum class Sinal { Vermelho, Amarelo, Verde };

std::string acao(Sinal sinal) {
    switch (sinal) {
        case Sinal::Vermelho:
            return "pare";
        case Sinal::Amarelo:
            return "atenção";
        case Sinal::Verde:
            return "siga";
    }
    return "?";
}

int main() {
    teste::igual("vermelho", acao(Sinal::Vermelho), "pare");
    teste::igual("amarelo", acao(Sinal::Amarelo), "atenção");
    teste::igual("verde", acao(Sinal::Verde), "siga");
}

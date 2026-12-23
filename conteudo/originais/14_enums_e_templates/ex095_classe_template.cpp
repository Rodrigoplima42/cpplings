// Exercício 95: Uma classe para vários tipos
//
// Uma classe também pode ser um molde. É assim que funciona o
// std::vector<int>: quem usa escolhe o tipo entre < >.
//
// Transforme Caixa em um template.

#include <string>

#include "teste.hpp"

class Caixa {
public:
    Caixa(int c) : conteudo(c) {}

    int abrir() const {
        return conteudo;
    }

private:
    int conteudo;
};

int main() {
    Caixa<int> numero(42);
    Caixa<std::string> texto("surpresa");

    teste::igual("numero.abrir()", numero.abrir(), 42);
    teste::igual("texto.abrir()", texto.abrir(), "surpresa");
}

// Exercício 15: Deixando o tipo com o compilador
//
// Com auto, o compilador descobre o tipo olhando para o valor. O tipo
// continua existindo e não muda mais: só não foi você que escreveu.

#include "teste.hpp"

int main() {
    auto quantidade;
    quantidade = 3;
    auto preco = 2.5;

    teste::igual("quantidade * preco", quantidade * preco, 7.5);
}

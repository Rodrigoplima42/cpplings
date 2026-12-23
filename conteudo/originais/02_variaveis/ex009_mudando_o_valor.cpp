// Exercício 9: Mudando o valor
//
// O tipo só aparece uma vez, quando a variável nasce. Para mudar o valor
// depois, use só o nome.

#include "teste.hpp"

int main() {
    int pontos = 10;
    int pontos = 25;

    teste::igual("pontos", pontos, 25);
}

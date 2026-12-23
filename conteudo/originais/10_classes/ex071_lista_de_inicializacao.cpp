// Exercício 71: Lista de inicialização
//
// Quando o corpo do construtor começa, os atributos já nasceram. Para um
// atributo const, aí já é tarde. A lista de inicialização dá o valor no
// momento em que ele nasce, entre os parênteses e a chave:
//   Porta(int a) : altura(a) {}
//
// Vale usá-la sempre, e não só com const.

#include "teste.hpp"

class Quarto {
public:
    Quarto(int n) {
        numero = n;
    }

    const int numero;
};

int main() {
    Quarto quarto(101);

    teste::igual("quarto.numero", quarto.numero, 101);
}

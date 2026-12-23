// Exercício 26: As chaves do if
//
// Sem chaves, só a primeira instrução depois do if pertence a ele. O recuo
// das linhas ajuda quem lê, mas para o C++ não significa nada.

#include "teste.hpp"

int main() {
    int saldo = 50;
    int preco = 80;
    bool comprou = false;

    if (saldo >= preco) {
        saldo = saldo - preco;
        comprou = true;
    }

    teste::igual("saldo", saldo, 50);
    teste::igual("comprou", comprou, false);
}

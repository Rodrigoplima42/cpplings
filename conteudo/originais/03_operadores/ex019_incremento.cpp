// Exercício 19: Somando um
//
// O ++ soma 1 a uma variável. O lugar dele importa:
//   ++a  soma primeiro e entrega o valor novo
//   a++  entrega o valor antigo e só depois soma

#include "teste.hpp"

int main() {
    int senha = 5;
    int proxima = senha++;

    teste::igual("senha", senha, 6);
    teste::igual("proxima", proxima, 6);
}

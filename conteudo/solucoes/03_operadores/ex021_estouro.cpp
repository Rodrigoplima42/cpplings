// Exercício 21: Quando o número não cabe
//
// Se o resultado de uma conta entre int passar de 2 bilhões e pouco, ele não
// cabe. Em C++ isso é um "comportamento indefinido": a linguagem não promete
// nada, e o programa pode dar um número absurdo ou coisa pior. O cpplings
// derruba o programa quando isso acontece.
//
// Não importa que soma seja long long: a conta é feita antes, entre dois int.

#include "teste.hpp"

int main() {
    long long janeiro = 2'000'000'000;
    long long fevereiro = 1'500'000'000;
    long long soma = janeiro + fevereiro;

    teste::igual("soma", soma, 3'500'000'000);
}

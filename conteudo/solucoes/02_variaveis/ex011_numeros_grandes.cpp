// Exercício 11: Números grandes
//
// Um int vai até cerca de 2 bilhões. Para números maiores existe o long long.
//
// Para ler melhor, dá para separar os algarismos com aspas simples:
// 1'000'000 é o mesmo que 1000000.

#include "teste.hpp"

int main() {
    long long populacao = 8'200'000'000;

    teste::igual("populacao", populacao, 8'200'000'000);
}

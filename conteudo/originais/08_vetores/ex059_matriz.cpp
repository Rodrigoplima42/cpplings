// Exercício 59: Linhas e colunas
//
// Um vector de vectors forma uma tabela. O primeiro índice é a linha, e o
// segundo é a coluna: tabela[linha][coluna].
//
// Esta tabela tem 2 linhas e 3 colunas.

#include <vector>

#include "teste.hpp"

int main() {
    std::vector<std::vector<int>> tabela = {
        {1, 2, 3},
        {4, 5, 6},
    };

    int soma = 0;
    for (int linha = 0; linha < 2; linha++) {
        for (int coluna = 0; coluna < 3; coluna++) {
            soma += tabela[coluna][linha];
        }
    }

    teste::igual("soma", soma, 21);
}

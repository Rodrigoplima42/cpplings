// Exercício 43: Uma função que chama a si mesma
//
// Uma função recursiva resolve um caso pequeno direto e, nos outros, chama a
// si mesma com um caso menor. Cada chamada ocupa um pouco de memória, em uma
// área chamada pilha. Sem um caso que pare tudo, a pilha enche.
//
// Aqui, o fatorial de 0, que é 1, passa direto pelo caso que deveria parar.

#include "teste.hpp"

int fatorial(int n) {
    if (n == 1) {
        return 1;
    }
    return n * fatorial(n - 1);
}

int main() {
    teste::igual("fatorial(5)", fatorial(5), 120);
    teste::igual("fatorial(0)", fatorial(0), 1);
}

// Exercício 76: Destrutor
//
// O destrutor roda sozinho quando o objeto some. O nome dele é o da classe
// com um til na frente: ~Porta() { ... }
//
// É o lugar certo para devolver o que o construtor pegou. O que foi criado
// com new[] é devolvido com delete[].

#include "teste.hpp"

class Caderno {
public:
    Caderno(int quantidade) : paginas(new int[quantidade]) {}

    ~Caderno() {
        delete[] paginas;
    }

    // Proíbe copiar: duas cópias tentariam devolver a mesma memória.
    Caderno(const Caderno&) = delete;
    Caderno& operator=(const Caderno&) = delete;

    int* paginas;
};

int main() {
    Caderno caderno(3);
    caderno.paginas[0] = 1;

    teste::igual("caderno.paginas[0]", caderno.paginas[0], 1);
}

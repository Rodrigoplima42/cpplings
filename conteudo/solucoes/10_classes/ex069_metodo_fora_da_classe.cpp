// Exercício 69: Método escrito fora da classe
//
// É comum a classe só anunciar os métodos, e o corpo deles vir depois. Aí é
// preciso dizer de qual classe é o método, com ::
//   void Porta::abrir() { ... }

#include "teste.hpp"

class Cofrinho {
public:
    void guardar(int valor);

    int total = 0;
};

void Cofrinho::guardar(int valor) {
    total += valor;
}

int main() {
    Cofrinho cofrinho;
    cofrinho.guardar(5);
    cofrinho.guardar(10);

    teste::igual("cofrinho.total", cofrinho.total, 15);
}

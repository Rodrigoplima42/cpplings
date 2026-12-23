// Exercício 78: Construtor da mãe
//
// Antes de a filha ficar pronta, a mãe precisa ser construída. Se o
// construtor da mãe pede valores, a filha os entrega na lista de
// inicialização, usando o nome da mãe:
//   Filha() : Mae(valor) {}

#include <string>

#include "teste.hpp"

class Animal {
public:
    Animal(std::string n) : nome(n) {}

    std::string nome;
};

class Gato : public Animal {
public:
    Gato() : Animal("Mimi") {}
};

int main() {
    Gato gato;

    teste::igual("gato.nome", gato.nome, "Mimi");
}

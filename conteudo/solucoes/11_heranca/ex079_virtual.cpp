// Exercício 79: Métodos virtuais
//
// Uma referência para a mãe pode apontar para qualquer filha. Mas, em C++,
// chamar um método por ela usa a versão da mãe, a não ser que o método seja
// virtual. Com virtual, vale a versão do objeto que está lá de verdade.

#include <string>

#include "teste.hpp"

class Animal {
public:
    virtual std::string som() const {
        return "...";
    }
};

class Pato : public Animal {
public:
    std::string som() const {
        return "Quá";
    }
};

std::string ouvir(const Animal& animal) {
    return animal.som() + "!";
}

int main() {
    teste::igual("ouvir(Pato())", ouvir(Pato()), "Quá!");
}

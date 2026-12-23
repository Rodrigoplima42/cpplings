// Exercício 80: override
//
// Para substituir um método da mãe, a assinatura tem que ser igual, inclusive
// o const do fim. Se não for, você cria outro método sem perceber.
//
// Escrever override no fim pede ao compilador que confira. Mantenha-o.

#include <string>

#include "teste.hpp"

class Animal {
public:
    virtual std::string som() const {
        return "...";
    }
};

class Porco : public Animal {
public:
    std::string som() const override {
        return "Oinc";
    }
};

std::string ouvir(const Animal& animal) {
    return animal.som() + "!";
}

int main() {
    teste::igual("ouvir(Porco())", ouvir(Porco()), "Oinc!");
}

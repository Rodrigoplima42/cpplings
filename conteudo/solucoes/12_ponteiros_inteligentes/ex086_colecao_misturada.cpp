// Exercício 86: Filhas em uma lista
//
// Um vector<Animal> só tem espaço para a parte Animal de cada item. Se você
// puser um Pato nele, a parte Pato é cortada fora, sem aviso.
//
// Para misturar filhas em uma lista, guarde ponteiros para a mãe.

#include <memory>
#include <string>
#include <vector>

#include "teste.hpp"

class Animal {
public:
    virtual ~Animal() {}
    virtual std::string som() const { return "..."; }
};

class Pato : public Animal {
public:
    std::string som() const override { return "Quá"; }
};

class Porco : public Animal {
public:
    std::string som() const override { return "Oinc"; }
};

int main() {
    std::vector<std::unique_ptr<Animal>> sitio;
    sitio.push_back(std::make_unique<Pato>());
    sitio.push_back(std::make_unique<Porco>());

    std::string coro;
    for (const auto& animal : sitio) {
        coro += animal->som() + "! ";
    }

    teste::igual("coro", coro, "Quá! Oinc! ");
}

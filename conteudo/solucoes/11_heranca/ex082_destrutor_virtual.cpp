// Exercício 82: Destruindo pela mãe
//
// Um delete em um ponteiro para a mãe só chama o destrutor da filha se o
// destrutor da mãe for virtual. Sem isso, a parte da filha não é limpa.
//
// Regra prática: se a classe tem algum método virtual, o destrutor dela
// também é.

#include "teste.hpp"

int abertos = 0;

class Recurso {
public:
    virtual ~Recurso() {}

    virtual void usar() {}
};

class Arquivo : public Recurso {
public:
    Arquivo() {
        abertos++;
    }

    ~Arquivo() {
        abertos--;
    }
};

int main() {
    Recurso* recurso = new Arquivo();
    recurso->usar();
    delete recurso;

    teste::igual("abertos", abertos, 0);
}

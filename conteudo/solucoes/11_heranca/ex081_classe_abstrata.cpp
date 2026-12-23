// Exercício 81: Classes incompletas
//
// Um método virtual que termina em "= 0" não tem corpo: a mãe só diz que ele
// existe, e cada filha tem que escrever o seu. Uma classe com um método
// desses pendente é abstrata, e não dá para criar objetos dela.

#include "teste.hpp"

class Forma {
public:
    virtual int area() const = 0;
};

class Quadrado : public Forma {
public:
    Quadrado(int l) : lado(l) {}

    int area() const override {
        return lado * lado;
    }

private:
    int lado;
};

int main() {
    Quadrado quadrado(4);

    teste::igual("quadrado.area()", quadrado.area(), 16);
}

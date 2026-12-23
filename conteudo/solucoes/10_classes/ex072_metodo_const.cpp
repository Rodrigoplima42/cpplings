// Exercício 72: Métodos que só olham
//
// const depois dos parênteses de um método promete que ele não muda o
// objeto. Só métodos assim podem ser chamados em um objeto const, como o que
// chega por uma referência const.

#include "teste.hpp"

class Terreno {
public:
    Terreno(int f, int l) : frente(f), lateral(l) {}

    int area() const {
        return frente * lateral;
    }

private:
    int frente;
    int lateral;
};

int dobro_da_area(const Terreno& terreno) {
    return terreno.area() * 2;
}

int main() {
    teste::igual("dobro_da_area", dobro_da_area(Terreno(10, 20)), 400);
}

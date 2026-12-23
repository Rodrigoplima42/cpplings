// Exercício 68: Público e privado
//
// class e struct são quase iguais. A diferença é que, em uma class, tudo é
// privado até você dizer o contrário com "public:". O que é privado só pode
// ser usado dentro da própria classe.

#include "teste.hpp"

class Lampada {
public:
    bool acesa = false;

    void ligar() {
        acesa = true;
    }
};

int main() {
    Lampada lampada;
    lampada.ligar();

    teste::igual("lampada.acesa", lampada.acesa, true);
}

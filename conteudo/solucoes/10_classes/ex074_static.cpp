// Exercício 74: De todos os objetos
//
// Cada objeto tem os seus próprios atributos. Um atributo "inline static"
// pertence à classe, e todos os objetos compartilham o mesmo. De fora, o
// acesso é pela classe: Classe::atributo.
//
// O contador de robôs precisa ser um só.

#include "teste.hpp"

class Robo {
public:
    Robo() {
        criados++;
    }

    inline static int criados = 0;
};

int main() {
    Robo a;
    Robo b;
    Robo c;

    teste::igual("Robo::criados", Robo::criados, 3);
}

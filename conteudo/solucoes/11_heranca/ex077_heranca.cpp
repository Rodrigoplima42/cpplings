// Exercício 77: Herança
//
// class Filha : public Mae quer dizer que Filha tem tudo o que Mae tem.
//
// Sem a palavra public, uma class herda em segredo: ela tem os métodos da
// mãe, mas ninguém de fora pode usá-los.

#include <string>

#include "teste.hpp"

class Animal {
public:
    std::string respirar() const {
        return "inspira, expira";
    }
};

class Cachorro : public Animal {
public:
    std::string latir() const {
        return "Au!";
    }
};

int main() {
    Cachorro cachorro;

    teste::igual("latir()", cachorro.latir(), "Au!");
    teste::igual("respirar()", cachorro.respirar(), "inspira, expira");
}

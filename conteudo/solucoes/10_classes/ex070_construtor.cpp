// Exercício 70: Construtor
//
// O construtor prepara o objeto quando ele nasce. Ele tem o mesmo nome da
// classe e nenhum tipo de retorno, nem void:
//   Porta(int a) { altura = a; }
//
// Crie o construtor de Filme.

#include <string>

#include "teste.hpp"

class Filme {
public:
    Filme(std::string t, int m) {
        titulo = t;
        minutos = m;
    }

    std::string resumo() {
        return titulo + " (" + std::to_string(minutos) + " min)";
    }

private:
    std::string titulo;
    int minutos = 0;
};

int main() {
    Filme filme("Central do Brasil", 110);

    teste::igual("filme.resumo()", filme.resumo(), "Central do Brasil (110 min)");
}

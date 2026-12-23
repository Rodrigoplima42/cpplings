// Exercício 54: Posições do vector
//
// As posições vão de 0 até size() - 1. Passar disso com colchetes é
// comportamento indefinido: em um programa comum, pode vir lixo em vez de um
// erro. O cpplings liga uma verificação que derruba o programa na hora.
//
// cores.at(i) faz o mesmo que cores[i], mas sempre confere a posição.

#include <string>
#include <vector>

#include "teste.hpp"

int main() {
    std::vector<std::string> cores = {"azul", "verde", "roxo"};
    std::string primeira = cores[0];
    std::string ultima = cores[cores.size() - 1];

    teste::igual("primeira", primeira, "azul");
    teste::igual("ultima", ultima, "roxo");
}

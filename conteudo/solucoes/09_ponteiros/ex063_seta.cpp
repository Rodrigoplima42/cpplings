// Exercício 63: A seta
//
// Para usar um método por meio de um ponteiro, primeiro é preciso chegar ao
// objeto: (*p).size(). Como isso é muito comum, existe um atalho: p->size().
//
// O ponto é para objetos e referências. A seta é para ponteiros.

#include <string>

#include "teste.hpp"

int main() {
    std::string nome = "Ana";
    std::string* ponteiro = &nome;

    teste::igual("tamanho", ponteiro->size(), 3);
}

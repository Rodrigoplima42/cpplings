// Exercício 92: Talvez tenha um valor
//
// Um std::optional ou guarda um valor, ou está vazio. É uma forma honesta de
// uma função dizer "não achei".
//   *o            o valor, mas só se você tiver certeza de que ele existe
//   o.value_or(x) o valor ou, se estiver vazio, x
//
// Quando não houver aluno com aquele número, use "ninguém".

#include <optional>
#include <string>

#include "teste.hpp"

std::optional<std::string> buscar_aluno(int numero) {
    if (numero == 1) {
        return "Ana";
    }
    return std::nullopt;
}

int main() {
    std::string primeiro = buscar_aluno(1).value_or("ninguém");
    std::string segundo = buscar_aluno(2).value_or("ninguém");

    teste::igual("primeiro", primeiro, "Ana");
    teste::igual("segundo", segundo, "ninguém");
}

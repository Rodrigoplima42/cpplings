// Exercício 84: Passando adiante
//
// Um unique_ptr é o único dono, então não pode ser copiado. Mas dá para
// passar o objeto a outro dono com std::move (de <utility>). Depois disso, o
// primeiro fica vazio.

#include <memory>
#include <utility>

#include "teste.hpp"

int main() {
    std::unique_ptr<int> ana = std::make_unique<int>(7);
    std::unique_ptr<int> bruno = std::move(ana);

    teste::igual("*bruno", *bruno, 7);
    teste::igual("ana ficou vazio", ana == nullptr, true);
}

// Exercício 85: Vários donos
//
// Um std::shared_ptr pode ter vários donos. Copiá-lo cria mais um dono do
// mesmo objeto, e o objeto só é apagado quando o último some. use_count diz
// quantos são.
//
// As duas pessoas deveriam dividir a mesma conta.

#include <memory>

#include "teste.hpp"

int main() {
    std::shared_ptr<int> ana = std::make_shared<int>(100);
    std::shared_ptr<int> bruno = std::make_shared<int>(100);

    *bruno = 70;

    teste::igual("*ana", *ana, 70);
    teste::igual("donos", ana.use_count(), 2);
}

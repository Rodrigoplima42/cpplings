// Exercício 42: Olhar sem mexer
//
// Copiar um texto grande só para lê-lo é desperdício, e uma referência evita
// a cópia. Mas uma referência comum serve para mudar o original, então ela
// não aceita um valor solto, como "banana".
//
// Com const, a função promete só olhar. Aí ela aceita qualquer coisa:
//   const std::string& texto
//
// Em C++, é assim que quase todo texto ou objeto chega a uma função.

#include <string>

#include "teste.hpp"

int contar_a(const std::string& texto) {
    int total = 0;
    for (char letra : texto) {
        if (letra == 'a') {
            total++;
        }
    }
    return total;
}

int main() {
    teste::igual("contar_a(\"banana\")", contar_a("banana"), 3);
}

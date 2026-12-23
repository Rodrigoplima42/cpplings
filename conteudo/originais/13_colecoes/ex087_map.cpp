// Exercício 87: De uma chave a um valor
//
// Um std::map liga chaves a valores. mapa[chave] acessa o valor e, se a
// chave ainda não existir, cria uma com valor zero.
//
// Conte quantas vezes cada fruta aparece.

#include <map>
#include <string>
#include <vector>

#include "teste.hpp"

int main() {
    std::vector<std::string> cesta = {"uva", "kiwi", "uva", "uva"};
    std::map<std::string, int> contagem;

    for (const std::string& fruta : cesta) {
        contagem[fruta] = 1;
    }

    teste::igual("contagem[\"uva\"]", contagem["uva"], 3);
    teste::igual("contagem[\"kiwi\"]", contagem["kiwi"], 1);
}

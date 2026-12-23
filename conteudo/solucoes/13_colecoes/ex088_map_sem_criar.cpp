// Exercício 88: Perguntando sem criar
//
// Os colchetes do map criam a chave que faltar, mesmo que você só quisesse
// olhar. Para perguntar se uma chave existe, use mapa.contains(chave).

#include <map>
#include <string>

#include "teste.hpp"

int main() {
    std::map<std::string, int> estoque = {{"uva", 10}, {"kiwi", 5}};

    bool tem_manga = estoque.contains("manga");

    teste::igual("tem_manga", tem_manga, false);
    teste::igual("estoque.size()", estoque.size(), 2);
}

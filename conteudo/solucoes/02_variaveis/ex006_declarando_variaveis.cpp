// Exercício 6: Declarando variáveis
//
// Uma variável guarda um valor. Em C++, você diz o tipo dela ao criá-la:
//   int          para números inteiros
//   std::string  para textos (vem de <string>)
//
// A partir daqui, muitos exercícios usam teste::igual(descrição, valor,
// esperado) para conferir sua resposta. Não mexa nessas linhas.

#include <string>

#include "teste.hpp"

int main() {
    int idade = 20;
    std::string nome = "Ana";

    teste::igual("idade", idade, 20);
    teste::igual("nome", nome, "Ana");
}

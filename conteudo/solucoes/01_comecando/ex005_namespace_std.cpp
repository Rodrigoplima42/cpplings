// Exercício 5: O que é esse std::
//
// Os nomes da biblioteca padrão ficam dentro de um "sobrenome", o std. O ::
// separa o sobrenome do nome: std::cout.
//
// Você vai ver por aí a linha "using namespace std;", que dispensa o
// sobrenome. Aqui não vamos usá-la, porque em programas grandes ela causa
// confusão entre nomes iguais.
//
// Saída esperada:
//   Tudo tem sobrenome

#include <iostream>

int main() {
    std::cout << "Tudo tem sobrenome" << "\n";
}

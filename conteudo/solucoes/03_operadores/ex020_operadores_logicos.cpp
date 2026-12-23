// Exercício 20: E, ou, não
//
// Para combinar condições:
//   &&  e: as duas precisam ser verdadeiras
//   ||  ou: basta uma
//   !   não: inverte
//
// Só entra quem é maior de idade e tem ingresso.

#include "teste.hpp"

int main() {
    int idade = 20;
    bool tem_ingresso = false;

    bool pode_entrar = idade >= 18 && tem_ingresso;

    teste::igual("pode_entrar", pode_entrar, false);
}

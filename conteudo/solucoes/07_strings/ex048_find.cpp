// Exercício 48: Procurando no texto
//
// texto.find(algo) devolve a posição em que achou. Quando não acha, devolve
// um número especial e enorme, o std::string::npos.
//
// Usado como bool, qualquer número diferente de zero vira true. Então
// "não achei" está virando "sim".

#include <string>

#include "teste.hpp"

int main() {
    std::string frase = "o cachorro dormiu";

    bool tem_cachorro = frase.find("cachorro") != std::string::npos;
    bool tem_gato = frase.find("gato") != std::string::npos;

    teste::igual("tem_cachorro", tem_cachorro, true);
    teste::igual("tem_gato", tem_gato, false);
}

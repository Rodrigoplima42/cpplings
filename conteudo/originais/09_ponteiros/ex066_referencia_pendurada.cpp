// Exercício 66: Apontando para o que já sumiu
//
// As variáveis de uma função somem quando ela termina. Devolver uma
// referência para uma delas é entregar o endereço de uma casa demolida.
//
// Devolva o valor em si. Não se preocupe com o custo: o C++ move o texto para
// fora da função, sem copiar.

#include <string>

#include "teste.hpp"

std::string& montar_cartao(const std::string& nome) {
    std::string cartao = "Feliz aniversário, " + nome + "!";
    return cartao;
}

int main() {
    teste::igual("cartão", montar_cartao("Ana"), "Feliz aniversário, Ana!");
}

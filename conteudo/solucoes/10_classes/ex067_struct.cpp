// Exercício 67: Juntando dados
//
// Um struct cria um tipo novo, que junta vários valores. Você acessa cada um
// com um ponto: livro.paginas.
//
// Ao contrário de uma função, a definição de um struct termina com um sinal
// depois da chave. Esquecê-lo é um dos erros mais comuns em C++.

#include <string>

#include "teste.hpp"

struct Livro {
    std::string titulo;
    int paginas = 0;
};

int main() {
    Livro livro;
    livro.titulo = "Dom Casmurro";
    livro.paginas = 256;

    teste::igual("livro.titulo", livro.titulo, "Dom Casmurro");
    teste::igual("livro.paginas", livro.paginas, 256);
}

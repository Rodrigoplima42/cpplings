// Exercício 38: Prometeu, tem que cumprir
//
// Uma função pode ser anunciada em uma linha, sem corpo, terminando em ponto
// e vírgula. É uma promessa ao compilador: "ela existe em algum lugar".
//
// Quem cobra a promessa é o ligador, que roda depois do compilador e junta as
// partes do programa. O erro dele tem uma cara diferente dos outros.

#include "teste.hpp"

int triplo(int numero);

int main() {
    teste::igual("triplo(5)", triplo(5), 15);
}

int triplo(int numero) {
    return numero * 3;
}

// Exercício 73: Protegendo o objeto
//
// Com os atributos privados, a mudança passa por um método, e ele pode
// recusar valores que não fazem sentido.
//
// Faça mudar_idade ignorar idades negativas.

#include "teste.hpp"

class Aluno {
public:
    void mudar_idade(int nova) {
        if (nova >= 0) {
            idade = nova;
        }
    }

    int ver_idade() const {
        return idade;
    }

private:
    int idade = 0;
};

int main() {
    Aluno aluno;
    aluno.mudar_idade(20);
    aluno.mudar_idade(-5);

    teste::igual("aluno.ver_idade()", aluno.ver_idade(), 20);
}

// Exercício 97: Lançando erros
//
// Com throw, você avisa que algo deu errado e interrompe a função ali mesmo:
//   throw std::invalid_argument("motivo");
//
// Faça sacar recusar valores maiores que o saldo. O saldo não pode mudar
// nesse caso.

#include <stdexcept>

#include "teste.hpp"

class Conta {
public:
    void sacar(int valor) {
        if (valor > saldo) {
            throw std::invalid_argument("saldo insuficiente");
        }
        saldo -= valor;
    }

    int saldo = 100;
};

int main() {
    Conta conta;
    conta.sacar(30);

    teste::igual("saldo depois de sacar 30", conta.saldo, 70);
    teste::lanca<std::invalid_argument>("sacar 500", [&] { conta.sacar(500); });
    teste::igual("saldo não mudou", conta.saldo, 70);
}

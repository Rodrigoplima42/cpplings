// Exercício 100: Desafio final: carrinho de compras
//
// Último exercício! Ele junta structs, classes, vectors, laços e exceções.
// Complete os quatro TODOs. O teste para no primeiro erro, então siga a
// ordem deles.

#include <stdexcept>
#include <string>
#include <vector>

#include "teste.hpp"

struct Item {
    std::string nome;
    double preco = 0;
    int quantidade = 0;

    double subtotal() const {
        // TODO 1: preço vezes quantidade
        return 0;
    }
};

class Carrinho {
public:
    void adicionar(const Item& item) {
        // TODO 3: lance std::invalid_argument se a quantidade for menor que 1
        itens.push_back(item);
    }

    double total() const {
        double soma = 0;
        // TODO 2: some o subtotal de cada item
        return soma;
    }

    /** Nomes dos itens com subtotal maior que o valor, na ordem em que entraram. */
    std::vector<std::string> nomes_acima_de(double valor) const {
        std::vector<std::string> nomes;
        // TODO 4: percorra os itens e guarde os nomes certos
        return nomes;
    }

private:
    std::vector<Item> itens;
};

int main() {
    Carrinho carrinho;
    carrinho.adicionar(Item{"café", 20.0, 2});
    carrinho.adicionar(Item{"pão", 1.5, 10});
    carrinho.adicionar(Item{"queijo", 45.0, 1});

    teste::igual("subtotal de 2 cafés", Item{"café", 20.0, 2}.subtotal(), 40.0);
    teste::igual("total()", carrinho.total(), 100.0);
    teste::lanca<std::invalid_argument>("quantidade zero", [&] {
        carrinho.adicionar(Item{"uva", 9.0, 0});
    });
    teste::igual("nomes_acima_de(30)", carrinho.nomes_acima_de(30),
                 std::vector<std::string>{"café", "queijo"});
}

#pragma once

#include <optional>
#include <string>
#include <variant>
#include <vector>

/** Um erro do g++ ou do ligador. Sem linha conhecida, ela é 0. */
struct Erro {
    std::string aviso;  // o nome do aviso que virou erro (ex.: "return-type"), ou vazio
    std::string mensagem;
    int linha = 0;
    int coluna = 0;
    std::string trecho;
};

/** O que derrubou o programa. Os códigos (ex.: "vazamento") vêm de lib/vigia.cpp. */
struct Queda {
    std::string codigo;
    std::string detalhe;
    int linha = 0;
    std::string trecho;
};

struct Passou {
    std::string saida;
};

struct NaoCompila {
    std::vector<Erro> erros;
};

/** Compilou, mas uma verificação falhou (sem queda) ou o programa caiu. */
struct Falhou {
    std::string saida;
    std::optional<Queda> queda;
};

struct SaidaDiferente {
    std::string esperada;
    std::string obtida;
};

/** Não terminou sozinho: estourou o tempo ou imprimiu sem parar. */
struct NaoTerminou {
    std::string saida;
};

/** O que aconteceu ao compilar e rodar um exercício. */
using Resultado = std::variant<Passou, NaoCompila, Falhou, SaidaDiferente, NaoTerminou>;

/** Junta uma lambda para cada caso, para usar com std::visit. */
template <class... Lambdas>
struct Casos : Lambdas... {
    using Lambdas::operator()...;
};

inline bool passou(const Resultado& r) {
    return std::holds_alternative<Passou>(r);
}

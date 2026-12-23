#pragma once

// Este arquivo é compilado de novo a cada vez que o aluno salva, então só inclui o que é leve.
#include <concepts>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

/** Verificações usadas pelos exercícios. A primeira que falha encerra o programa. */
namespace teste {

namespace interno {

template <class T>
concept Texto = std::convertible_to<const T&, std::string_view>;

template <class T>
concept Inteiro = std::integral<T> && !std::same_as<T, bool> && !std::same_as<T, char>;

template <class A, class B>
concept Comparaveis = (Texto<A> && Texto<B>) || requires(const A& a, const B& b) {
    { a == b } -> std::convertible_to<bool>;
};

template <class A, class B>
bool sao_iguais(const A& a, const B& b) {
    if constexpr (Texto<A> && Texto<B>) {
        return std::string_view(a) == std::string_view(b);
    } else if constexpr (Inteiro<A> && Inteiro<B>) {
        return std::cmp_equal(a, b);
    } else if constexpr (std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
                         && (std::floating_point<A> || std::floating_point<B>)) {
        double diferenca = static_cast<double>(a) - static_cast<double>(b);
        return diferenca < 1e-9 && diferenca > -1e-9;
    } else {
        return a == b;
    }
}

template <class T>
std::string mostrar(const T& valor) {
    if constexpr (Texto<T>) {
        std::string texto = "\"";
        for (char c : std::string_view(valor)) {
            if (c == '\n') texto += "\\n";
            else texto += c;
        }
        return texto + '"';
    } else if constexpr (std::same_as<T, char>) {
        return valor == '\0' ? "'\\0'" : std::string("'") + valor + "'";
    } else if constexpr (std::same_as<T, bool>) {
        return valor ? "true" : "false";
    } else if constexpr (std::floating_point<T>) {
        char texto[64];
        std::snprintf(texto, sizeof texto, "%.15g", static_cast<double>(valor));
        return texto;
    } else if constexpr (std::integral<T>) {
        return std::to_string(valor);
    } else if constexpr (std::same_as<T, std::nullptr_t>) {
        return "nullptr";
    } else if constexpr (requires { valor.begin() != valor.end(); }) {
        std::string texto = "{";
        for (const auto& item : valor) {
            if (texto.size() > 1) texto += ", ";
            texto += mostrar(item);
        }
        return texto + "}";
    } else if constexpr (requires { valor.first; valor.second; }) {
        return mostrar(valor.first) + ": " + mostrar(valor.second);
    } else if constexpr (requires { valor.has_value(); }) {
        return valor.has_value() ? mostrar(*valor) : "(vazio)";
    } else if constexpr (requires { valor == nullptr; }) {
        return valor == nullptr ? "nullptr" : "um ponteiro que não é nulo";
    } else {
        return "(outro valor)";
    }
}

inline void passou(std::string_view descricao) {
    std::cout << "✓ " << descricao << '\n';
}

[[noreturn]] inline void falhou(std::string_view descricao, const std::string& esperado,
                                const std::string& obtido) {
    std::cout << "✗ " << descricao << "\n    esperado: " << esperado
              << "\n    obtido:   " << obtido << std::endl;
    std::_Exit(1);
}

}  // namespace interno

/** Passa se o valor obtido for igual ao esperado. */
template <class A, class B>
void igual(std::string_view descricao, const A& obtido, const B& esperado) {
    static_assert(interno::Comparaveis<A, B>, "os dois valores são de tipos que não dá para comparar");
    if constexpr (interno::Comparaveis<A, B>) {
        if (interno::sao_iguais(obtido, esperado)) {
            interno::passou(descricao);
        } else {
            interno::falhou(descricao, interno::mostrar(esperado), interno::mostrar(obtido));
        }
    }
}

/** Passa se a ação lançar uma exceção do tipo indicado. */
template <class Excecao, class Acao>
void lanca(std::string_view descricao, Acao acao) {
    try {
        acao();
    } catch (const Excecao&) {
        interno::passou(descricao);
        return;
    } catch (...) {
        interno::falhou(descricao, "lançar a exceção certa", "lançou uma exceção de outro tipo");
    }
    interno::falhou(descricao, "lançar uma exceção", "nenhuma exceção");
}

}  // namespace teste

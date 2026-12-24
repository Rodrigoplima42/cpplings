#include "realce.hpp"

#include "terminal.hpp"

#include <algorithm>
#include <array>

namespace {

constexpr auto PALAVRAS = std::to_array<std::string_view>({
    "auto", "break", "case", "catch", "class", "concept", "const", "constexpr", "continue", "default", "delete",
    "do", "else", "enum", "explicit", "false", "final", "for", "friend", "if", "inline", "namespace", "new",
    "noexcept", "nullptr", "operator", "override", "private", "protected", "public", "requires", "return",
    "sizeof", "static", "static_cast", "struct", "switch", "template", "this", "throw", "true", "try",
    "typename", "using", "virtual", "while",
});

constexpr auto TIPOS = std::to_array<std::string_view>({
    "bool", "char", "double", "float", "int", "long", "short", "signed", "unsigned", "void",
});

/** Quantos bytes tem um pedaço do código, e a cor dele. */
struct Parte {
    std::size_t tamanho;
    std::string (*cor)(const std::string&);
};

std::string sem_cor(const std::string& s) { return s; }

// As funções de <cctype> não servem: elas não aceitam os bytes das letras com acento.
bool algarismo(char c) { return c >= '0' && c <= '9'; }
bool maiuscula(char c) { return c >= 'A' && c <= 'Z'; }
bool de_nome(char c) { return algarismo(c) || maiuscula(c) || (c >= 'a' && c <= 'z') || c == '_'; }

/** O tamanho da palavra que começa o código, ou 0. */
std::size_t nome(std::string_view codigo) {
    return std::ranges::find_if_not(codigo, de_nome) - codigo.begin();
}

std::size_t ate(std::string_view codigo, std::string_view fim) {
    auto achado = codigo.find(fim);
    return achado == std::string_view::npos ? codigo.size() : achado + fim.size();
}

/** Até a aspa igual à que abriu, sem contar as que vêm depois de uma barra invertida. */
std::size_t fim_do_texto(std::string_view codigo) {
    for (std::size_t i = 1; i < codigo.size(); i++) {
        if (codigo[i] == '\\') i++;
        else if (codigo[i] == codigo[0]) return i + 1;
    }
    return codigo.size();
}

/** Um número pode ter um ponto e aspas simples no meio: 3.14 e 1'000'000. */
std::size_t fim_do_numero(std::string_view codigo) {
    std::size_t fim = nome(codigo);
    while (fim + 1 < codigo.size() && (codigo[fim] == '.' || codigo[fim] == '\'') && algarismo(codigo[fim + 1])) {
        fim += 1 + nome(codigo.substr(fim + 1));
    }
    return fim;
}

bool esta_em(const auto& lista, std::string_view palavra) {
    return std::ranges::find(lista, palavra) != lista.end();
}

Parte proxima_parte(std::string_view codigo) {
    if (codigo.starts_with("//")) return {codigo.size(), verde};
    if (codigo.starts_with("/*")) return {ate(codigo, "*/"), verde};
    if (codigo.starts_with('#')) return {1 + nome(codigo.substr(1)), magenta};
    if (codigo.starts_with('"') || codigo.starts_with('\'')) return {fim_do_texto(codigo), amarelo};
    if (algarismo(codigo[0])) return {fim_do_numero(codigo), amarelo};
    if (codigo.starts_with("std::")) return {5 + nome(codigo.substr(5)), ciano};

    const std::size_t tamanho = nome(codigo);
    const std::string_view palavra = codigo.substr(0, tamanho);
    if (tamanho == 0) return {1, sem_cor};
    if (esta_em(PALAVRAS, palavra)) return {tamanho, magenta};
    if (esta_em(TIPOS, palavra) || maiuscula(palavra[0])) return {tamanho, ciano};
    return {tamanho, sem_cor};
}

}  // namespace

std::string colorir(std::string_view linha) {
    const bool inclusao = linha.find("#include") != std::string_view::npos;
    std::string colorida;
    while (!linha.empty()) {
        // Em #include <vector>, o nome é um texto, só que entre < e >.
        bool nome_incluido = inclusao && linha.starts_with('<');
        auto [tamanho, cor] = nome_incluido ? Parte{ate(linha, ">"), amarelo} : proxima_parte(linha);
        colorida += cor(std::string(linha.substr(0, tamanho)));
        linha.remove_prefix(tamanho);
    }
    return colorida;
}

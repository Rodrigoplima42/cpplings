#include "texto.hpp"

namespace texto {

namespace {
constexpr std::string_view ESPACOS = " \t\r\n";
}

std::vector<std::string> linhas(std::string_view s) {
    std::vector<std::string> resultado;
    while (!s.empty()) {
        auto fim = s.find('\n');
        resultado.emplace_back(s.substr(0, fim));
        if (fim == std::string_view::npos) break;
        s.remove_prefix(fim + 1);
    }
    return resultado;
}

std::string juntar(const std::vector<std::string>& partes, std::string_view separador) {
    std::string resultado;
    for (std::size_t i = 0; i < partes.size(); i++) {
        if (i > 0) resultado += separador;
        resultado += partes[i];
    }
    return resultado;
}

std::string repetir(std::string_view s, int vezes) {
    std::string resultado;
    for (int i = 0; i < vezes; i++) resultado += s;
    return resultado;
}

std::string aparar(std::string_view s) {
    auto inicio = s.find_first_not_of(ESPACOS);
    return inicio == std::string_view::npos ? "" : aparar_fim(s.substr(inicio));
}

std::string aparar_fim(std::string_view s) {
    return std::string(s.substr(0, s.find_last_not_of(ESPACOS) + 1));
}

std::string recuar(std::string_view s) {
    std::string resultado;
    for (const auto& linha : linhas(s)) resultado += "  " + linha + "\n";
    return resultado;
}

void trocar_tudo(std::string& s, std::string_view de, std::string_view para) {
    for (auto i = s.find(de); i != std::string::npos; i = s.find(de, i + para.size())) {
        s.replace(i, de.size(), para);
    }
}

}  // namespace texto

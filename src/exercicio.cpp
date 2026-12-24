#include "exercicio.hpp"

#include "texto.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>

namespace fs = std::filesystem;

int Exercicio::numero() const {
    return std::stoi(nome.substr(2, 3));
}

std::string Exercicio::titulo() const {
    std::string primeira = texto::linhas(ler_arquivo(original())).at(0);
    return texto::aparar(primeira.substr(primeira.find(':') + 1));
}

fs::path Exercicio::arquivo() const {
    return raiz / "exercicios" / topico / (nome + ".cpp");
}

fs::path Exercicio::original() const {
    return raiz / "conteudo/originais" / topico / (nome + ".cpp");
}

fs::path Exercicio::solucao() const {
    return raiz / "conteudo/solucoes" / topico / (nome + ".cpp");
}

std::vector<std::string> Exercicio::dicas() const {
    std::vector<std::string> resultado(1);
    for (const auto& linha : texto::linhas(ler_arquivo(raiz / "conteudo/dicas" / topico / (nome + ".txt")))) {
        if (linha == "~") resultado.emplace_back();
        else resultado.back() += linha + "\n";
    }
    for (auto& dica : resultado) dica = texto::aparar(dica);
    return resultado;
}

std::vector<std::string> Exercicio::teoria() const {
    const fs::path arquivo = raiz / "conteudo/teoria" / topico / (nome + ".txt");
    return fs::exists(arquivo) ? texto::linhas(ler_arquivo(arquivo)) : std::vector<std::string>();
}

std::optional<std::string> Exercicio::entrada() const {
    return bloco_do_cabecalho("// Entrada do programa:");
}

std::optional<std::string> Exercicio::saida_esperada() const {
    return bloco_do_cabecalho("// Saída esperada:");
}

std::optional<std::string> Exercicio::bloco_do_cabecalho(std::string_view marca) const {
    constexpr std::string_view PREFIXO = "//   ";
    std::string bloco;
    bool dentro = false;
    for (const auto& linha : texto::linhas(ler_arquivo(original()))) {
        if (linha == marca) {
            dentro = true;
        } else if (dentro) {
            if (!linha.starts_with(PREFIXO)) break;
            bloco += linha.substr(PREFIXO.size()) + "\n";
        }
    }
    return dentro ? std::optional(bloco) : std::nullopt;
}

std::string ler_arquivo(const fs::path& arquivo) {
    std::ifstream leitor(arquivo, std::ios::binary);
    if (!leitor) throw std::runtime_error("Não consegui ler " + arquivo.string());
    return std::string(std::istreambuf_iterator<char>(leitor), {});
}

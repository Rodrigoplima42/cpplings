#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

/**
 * Um exercício do curso. O original, a solução, as dicas e a teoria ficam em conteudo/ e nunca
 * mudam; o aluno edita a cópia que está em exercicios/.
 */
struct Exercicio {
    std::filesystem::path raiz;
    std::string topico;
    std::string nome;

    /** ex039_sobrecarga -> 39 */
    int numero() const;

    /** A primeira linha do arquivo é sempre "// Exercício 39: Título". */
    std::string titulo() const;

    std::filesystem::path arquivo() const;
    std::filesystem::path original() const;
    std::filesystem::path solucao() const;

    /** Dicas da mais leve para a mais direta, separadas por uma linha com "~". */
    std::vector<std::string> dicas() const;

    /** O que está por trás do exercício. A primeira linha é o título. Vazia se não houver. */
    std::vector<std::string> teoria() const;

    /** A entrada e a saída ficam nos comentários do cabeçalho, para o aluno também poder ver. */
    std::optional<std::string> entrada() const;
    std::optional<std::string> saida_esperada() const;

private:
    std::optional<std::string> bloco_do_cabecalho(std::string_view marca) const;
};

std::string ler_arquivo(const std::filesystem::path& arquivo);

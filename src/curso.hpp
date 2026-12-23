#pragma once

#include "exercicio.hpp"

#include <filesystem>
#include <set>
#include <string>
#include <vector>

/** A lista de exercícios e o progresso do aluno. */
class Curso {
public:
    explicit Curso(const std::filesystem::path& raiz);

    /** Cria em exercicios/ as cópias que ainda não existem, sem tocar nas que o aluno já editou. */
    void preparar_exercicios() const;

    const std::vector<Exercicio>& exercicios() const { return exercicios_; }
    int total() const { return static_cast<int>(exercicios_.size()); }
    int total_feitos() const;
    bool feito(const Exercicio& e) const { return feitos_.contains(e.nome); }

    void marcar_feito(const Exercicio& e);
    void recomecar(const Exercicio& e);
    /** Devolve todos os exercícios ao original e apaga o progresso. */
    void recomecar_tudo();

    /** Estas devolvem nullptr quando não há um exercício assim. */
    const Exercicio* por_numero(int numero) const;
    const Exercicio* primeiro_pendente() const;
    /** O próximo pendente depois do atual; se não houver, volta aos que foram pulados. */
    const Exercicio* proximo_pendente(const Exercicio& atual) const;

private:
    std::filesystem::path arquivo_progresso_;
    std::vector<Exercicio> exercicios_;
    std::set<std::string> feitos_;

    void copiar_original(const Exercicio& e) const;
    void salvar() const;
};

#pragma once

#include "curso.hpp"
#include "executor.hpp"
#include "terminal.hpp"

#include <optional>
#include <string>

/** Observa o arquivo do exercício atual, reavalia a cada vez que é salvo e responde às teclas. */
class ModoInterativo {
public:
    ModoInterativo(Curso& curso, Executor& executor, Terminal& terminal)
        : curso_(curso), executor_(executor), terminal_(terminal) {}

    void rodar(const Exercicio& inicial);

private:
    Curso& curso_;
    Executor& executor_;
    Terminal& terminal_;

    const Exercicio* atual_ = nullptr;
    Resultado resultado_;
    std::string conteudo_;
    int dicas_visiveis_ = 0;
    bool confirmando_recomeco_ = false;
    bool na_teoria_ = false;
    std::string aviso_;

    /** Estas duas devolvem false quando é hora de sair. */
    bool tratar(int tecla);
    bool avancar();

    void ir_para(const Exercicio& exercicio);
    void avaliar();
    void desenhar() const;
    std::string botoes() const;
    void escolher_no_mapa();
    void confirmar_recomeco_de_tudo();
    /** O que foi digitado até o Enter, ou vazio se a pessoa desistiu com Esc. */
    std::optional<std::string> digitar(std::size_t limite, bool (*aceita)(int)) const;
    void ecoar(const std::string& texto) const;
    bool arquivo_mudou() const;
    std::optional<std::string> tentar_ler() const;
};

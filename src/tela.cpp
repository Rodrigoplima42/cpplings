#include "tela.hpp"

#include "explicador.hpp"
#include "realce.hpp"
#include "terminal.hpp"
#include "texto.hpp"

#include <algorithm>
#include <format>
#include <iostream>

namespace tela {

namespace {

constexpr std::size_t MAX_ERROS = 3;
constexpr std::size_t MAX_LINHAS_SEM_FIM = 8;
constexpr int LARGURA_BARRA = 30;

void saida_do_programa(const std::string& saida) {
    if (texto::aparar(saida).empty()) return;
    std::cout << apagado("Saída do programa:") << '\n';
    for (const auto& linha : texto::linhas(saida)) {
        std::string recuada = "  " + linha;
        if (linha.starts_with("✓")) recuada = verde(recuada);
        if (linha.starts_with("✗")) recuada = vermelho(recuada);
        std::cout << recuada << '\n';
    }
    std::cout << '\n';
}

/** A linha do código com problema e, quando se sabe a coluna, uma seta embaixo dela. */
void problema(int linha, int coluna, const std::string& mensagem, const std::string& trecho) {
    std::cout << vermelho(linha > 0 ? std::format("linha {}: ", linha) : "") << mensagem << '\n';
    if (!texto::aparar(trecho).empty()) {
        std::string margem = std::format("{:5} | ", linha);
        std::cout << apagado(margem) << trecho << '\n';
        if (coluna > 0) std::cout << std::string(margem.size() + coluna - 1, ' ') << vermelho("^") << '\n';
    }
    std::cout << '\n';
}

void primeira_diferenca(const std::string& esperada, const std::string& obtida) {
    auto a = texto::linhas(esperada);
    auto b = texto::linhas(obtida);
    for (std::size_t i = 0; i < std::max(a.size(), b.size()); i++) {
        std::string linha_esperada = i < a.size() ? '"' + a[i] + '"' : "(nada)";
        std::string linha_obtida = i < b.size() ? '"' + b[i] + '"' : "(nada)";
        if (linha_esperada == linha_obtida) continue;
        std::cout << "  A primeira diferença está na linha " << i + 1 << " da saída:\n"
                  << "    esperado: " << linha_esperada << '\n'
                  << "    obtido:   " << linha_obtida << '\n';
        return;
    }
}

void reprovado(const std::string& motivo) {
    std::cout << vermelho(negrito("✗ " + motivo)) << '\n';
}

}  // namespace

void cabecalho(const Curso& curso, const Exercicio& e) {
    int cheio = curso.total_feitos() * LARGURA_BARRA / curso.total();
    std::cout << negrito("CPPLINGS") << "  " << verde(texto::repetir("█", cheio))
              << apagado(texto::repetir("░", LARGURA_BARRA - cheio)) << "  "
              << curso.total_feitos() << '/' << curso.total() << "\n\n"
              << negrito(std::format("Exercício {}: {}", e.numero(), e.titulo())) << '\n'
              << ciano(caminho(e.arquivo())) << "\n\n";
}

void resultado(const Resultado& r) {
    std::visit(Casos{
        [](const Passou& p) {
            saida_do_programa(p.saida);
            std::cout << verde(negrito("✓ Passou!")) << '\n';
        },
        [](const NaoCompila& n) {
            reprovado("Ainda não compila");
            std::cout << '\n';
            for (std::size_t i = 0; i < std::min(n.erros.size(), MAX_ERROS); i++) {
                const Erro& e = n.erros[i];
                problema(e.linha, e.coluna, e.mensagem, e.trecho);
            }
            if (n.erros.size() > MAX_ERROS) {
                std::cout << apagado(std::format("... e mais {} erro(s). Comece pelo primeiro: "
                                                 "os outros costumam ser consequência.",
                                                 n.erros.size() - MAX_ERROS)) << '\n';
            }
        },
        [](const Falhou& f) {
            saida_do_programa(f.saida);
            if (!f.queda) {
                reprovado("Compila, mas ainda não está certo");
            } else {
                bool vazou = f.queda->codigo == "vazamento";
                reprovado(vazou ? "Roda até o fim, mas vaza memória" : "Compila, mas quebra ao rodar");
                std::cout << '\n';
                problema(f.queda->linha, 0, f.queda->detalhe, f.queda->trecho);
            }
        },
        [](const SaidaDiferente& s) {
            saida_do_programa(s.obtida);
            reprovado("Compila, mas a saída não é a esperada");
            primeira_diferenca(s.esperada, s.obtida);
        },
        [](const NaoTerminou& n) {
            auto linhas = texto::linhas(n.saida);
            if (linhas.size() > MAX_LINHAS_SEM_FIM) linhas.resize(MAX_LINHAS_SEM_FIM);
            saida_do_programa(texto::juntar(linhas, "\n"));
            reprovado("O programa não termina");
        },
    }, r);
}

void dicas(const Exercicio& e, const Resultado& r, int quantas) {
    std::cout << '\n';
    if (auto explicacao = explicar(r)) {
        std::cout << amarelo(negrito("O que esse erro quer dizer")) << '\n' << texto::recuar(*explicacao) << '\n';
    }
    const auto todas = e.dicas();
    for (int i = 0; i < std::min(quantas, static_cast<int>(todas.size())); i++) {
        std::cout << amarelo(negrito(std::format("Dica {} de {}", i + 1, todas.size()))) << '\n'
                  << texto::recuar(todas[i]) << '\n';
    }
}

void teoria(const Exercicio& e) {
    const auto linhas = e.teoria();
    if (linhas.empty()) return;
    std::cout << amarelo(negrito("Teoria: " + linhas.front())) << '\n';
    for (std::size_t i = 1; i < linhas.size(); i++) {
        bool codigo = linhas[i].starts_with("    ");
        std::cout << (linhas[i].empty() ? "" : "  ") << (codigo ? colorir(linhas[i]) : linhas[i]) << '\n';
    }
}

void solucao(const Exercicio& e) {
    std::cout << apagado("Compare com uma solução possível: " + caminho(e.solucao())) << '\n';
}

void mapa(const Curso& curso, const Exercicio& atual) {
    std::cout << negrito(std::format("Progresso: {}/{}", curso.total_feitos(), curso.total())) << "\n\n";
    const auto& todos = curso.exercicios();
    for (std::size_t i = 0; i < todos.size();) {
        const std::string& topico = todos[i].topico;
        int primeiro = todos[i].numero(), ultimo = primeiro;
        std::string marcas;
        for (; i < todos.size() && todos[i].topico == topico; i++) {
            ultimo = todos[i].numero();
            if (&todos[i] == &atual) marcas += amarelo("▶");
            else marcas += curso.feito(todos[i]) ? verde("✓") : apagado("·");
        }
        std::cout << std::format("  {:<28} {:3} a {:<3}  {}\n", topico, primeiro, ultimo, marcas);
    }
    std::cout << '\n';
}

void lista_completa(const Curso& curso) {
    std::string topico;
    for (const auto& e : curso.exercicios()) {
        if (e.topico != topico) std::cout << negrito(topico = e.topico) << '\n';
        std::cout << std::format("  {} {:3}  {}\n", curso.feito(e) ? verde("✓") : apagado("·"), e.numero(), e.titulo());
    }
    std::cout << "\nFeitos: " << curso.total_feitos() << '/' << curso.total() << '\n';
}

void fim() {
    std::cout << verde(negrito("Você terminou todos os exercícios. Parabéns!")) << '\n';
}

std::string caminho(const std::filesystem::path& arquivo) {
    auto relativo = arquivo.lexically_relative(std::filesystem::current_path()).string();
    return relativo.empty() || relativo.starts_with("..") ? arquivo.string() : relativo;
}

}  // namespace tela

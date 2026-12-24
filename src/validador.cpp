#include "validador.hpp"

#include "explicador.hpp"
#include "processo.hpp"
#include "texto.hpp"

#include <algorithm>
#include <atomic>
#include <iostream>
#include <thread>

namespace {

constexpr std::size_t MINIMO_DICAS = 2;

/** Em uma linha só, o motivo de o exercício não ter passado. */
std::string resumir(const Resultado& r) {
    return std::visit(Casos{
        [](const Passou&) -> std::string { return "passou"; },
        [](const NaoCompila& n) {
            return "linha " + std::to_string(n.erros[0].linha) + ": " + n.erros[0].mensagem;
        },
        [](const Falhou& f) { return f.queda ? f.queda->codigo + ": " + f.queda->detalhe : f.saida; },
        [](const SaidaDiferente& s) { return "saída diferente: " + s.obtida; },
        [](const NaoTerminou&) -> std::string { return "não termina"; },
    }, r);
}

std::vector<std::string> problemas(const Exercicio& e, Executor& executor) {
    std::vector<std::string> achados;
    Resultado original = executor.avaliar(e, e.original());
    if (passou(original)) achados.push_back("o original já passa sem o aluno fazer nada");

    auto falhou = std::get_if<Falhou>(&original);
    bool precisa_explicar = std::holds_alternative<NaoCompila>(original) || (falhou && falhou->queda);
    if (precisa_explicar && !explicar(original)) achados.push_back("falta explicar: " + resumir(original));

    int linha = 1;
    if (auto n = std::get_if<NaoCompila>(&original)) linha = n->erros[0].linha;
    if (falhou && falhou->queda) linha = falhou->queda->linha;
    if (linha == 0) achados.push_back("o erro não aponta uma linha: " + resumir(original));

    Resultado solucao = executor.avaliar(e, e.solucao());
    if (!passou(solucao)) achados.push_back("a solução não passa: " + resumir(solucao));
    if (e.dicas().size() < MINIMO_DICAS) {
        achados.push_back("tem menos de " + std::to_string(MINIMO_DICAS) + " dicas");
    }
    if (e.teoria().empty()) achados.push_back("falta a teoria");
    return achados;
}

}  // namespace

bool validar(const std::vector<Exercicio>& exercicios, Executor& executor) {
    std::vector<std::vector<std::string>> achados(exercicios.size());
    std::atomic<std::size_t> proximo = 0;
    {
        std::vector<std::jthread> threads;
        for (unsigned i = 0; i < std::max(1u, std::thread::hardware_concurrency()); i++) {
            threads.emplace_back([&] {
                for (std::size_t n = proximo++; n < exercicios.size(); n = proximo++) {
                    try {
                        achados[n] = problemas(exercicios[n], executor);
                    } catch (const Interrompido&) {
                        return;
                    } catch (const std::exception& erro) {
                        achados[n] = {erro.what()};
                    }
                }
            });
        }
    }
    if (interrompido()) throw Interrompido();

    int total = 0;
    for (std::size_t i = 0; i < exercicios.size(); i++) {
        for (const auto& problema : achados[i]) {
            std::cout << "✗ " << exercicios[i].nome << ": " << problema << '\n';
            total++;
        }
    }
    std::cout << exercicios.size() << " exercícios conferidos, " << total << " problema(s).\n";
    return total == 0;
}

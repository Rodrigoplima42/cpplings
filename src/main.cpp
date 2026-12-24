#include "curso.hpp"
#include "executor.hpp"
#include "modo_interativo.hpp"
#include "processo.hpp"
#include "tela.hpp"
#include "terminal.hpp"
#include "validador.hpp"

#include <charconv>
#include <cstdlib>
#include <iostream>
#include <optional>

namespace {

constexpr auto AJUDA = R"(Uso: ./cpplings [comando]

  (sem comando)       modo interativo: reavalia a cada vez que você salva o arquivo
  rodar [n]           avalia um exercício uma vez
  dica [n] [quantas]  mostra a primeira dica, ou as primeiras "quantas"
  teoria [n]          explica a teoria por trás do exercício
  lista               mostra todos os exercícios e o que já foi feito
  recomecar <n>       devolve o exercício ao estado original
  validar [n...]      confere o conteúdo do curso, todo ou só estes (para quem edita os exercícios)
  ajuda               mostra este texto

Sem o número, rodar, dica e teoria usam o primeiro exercício pendente.
)";

std::optional<int> numero(const std::string& texto) {
    int n = 0;
    auto [fim, erro] = std::from_chars(texto.data(), texto.data() + texto.size(), n);
    return erro == std::errc() && fim == texto.data() + texto.size() ? std::optional(n) : std::nullopt;
}

const Exercicio* escolher(const std::string& pedido, const Curso& curso) {
    auto n = numero(pedido);
    const Exercicio* escolhido = n ? curso.por_numero(*n) : nullptr;
    if (escolhido == nullptr) std::cerr << "Não existe o exercício \"" << pedido << "\".\n";
    return escolhido;
}

/** O exercício pedido no segundo argumento ou, sem ele, o primeiro pendente. */
const Exercicio* escolher(const std::vector<std::string>& args, const Curso& curso) {
    if (args.size() < 2) {
        const Exercicio* pendente = curso.primeiro_pendente();
        if (pendente == nullptr) tela::fim();
        return pendente;
    }
    return escolher(args[1], curso);
}

int executar_comando(const std::vector<std::string>& args, const std::filesystem::path& raiz) {
    const std::string comando = args.empty() ? "" : args[0];
    if (comando == "ajuda" || comando == "-h" || comando == "--help") {
        std::cout << AJUDA;
        return 0;
    }

    Curso curso(raiz);
    curso.preparar_exercicios();
    Executor executor(raiz);

    if (comando.empty()) {
        // Com tudo feito, abre no último: é pelo menu que se revê um exercício ou se reseta tudo.
        const Exercicio* pendente = curso.primeiro_pendente();
        Terminal terminal;
        ModoInterativo(curso, executor, terminal).rodar(pendente ? *pendente : curso.exercicios().back());
        return 0;
    }
    if (comando == "rodar") {
        const Exercicio* e = escolher(args, curso);
        if (e == nullptr) return 1;
        Resultado resultado = executor.avaliar(*e, e->arquivo());
        if (passou(resultado)) curso.marcar_feito(*e);
        tela::cabecalho(curso, *e);
        tela::resultado(resultado);
        if (passou(resultado)) tela::solucao(*e);
        return passou(resultado) ? 0 : 1;
    }
    if (comando == "dica") {
        const Exercicio* e = escolher(args, curso);
        if (e == nullptr) return 1;
        int quantas = args.size() > 2 ? numero(args[2]).value_or(1) : 1;
        tela::cabecalho(curso, *e);
        tela::dicas(*e, executor.avaliar(*e, e->arquivo()), quantas);
        return 0;
    }
    if (comando == "teoria") {
        const Exercicio* e = escolher(args, curso);
        if (e == nullptr) return 1;
        tela::cabecalho(curso, *e);
        tela::teoria(*e);
        return 0;
    }
    if (comando == "lista") {
        tela::lista_completa(curso);
        return 0;
    }
    if (comando == "recomecar") {
        if (args.size() < 2) {
            std::cerr << "Diga qual exercício: ./cpplings recomecar 12\n";
            return 1;
        }
        const Exercicio* e = escolher(args, curso);
        if (e == nullptr) return 1;
        curso.recomecar(*e);
        std::cout << "Pronto: " << tela::caminho(e->arquivo()) << " voltou ao original.\n";
        return 0;
    }
    if (comando == "validar") {
        std::vector<Exercicio> escolhidos;
        for (std::size_t i = 1; i < args.size(); i++) {
            const Exercicio* e = escolher(args[i], curso);
            if (e == nullptr) return 1;
            escolhidos.push_back(*e);
        }
        return validar(escolhidos.empty() ? curso.exercicios() : escolhidos, executor) ? 0 : 1;
    }

    std::cerr << "Não conheço o comando \"" << comando << "\".\n\n" << AJUDA;
    return 1;
}

}  // namespace

int main(int argc, char** argv) {
    // O explicador reconhece as mensagens do g++ em inglês, seja qual for o idioma do sistema.
    setenv("LC_ALL", "C.UTF-8", 1);
    unsetenv("LANGUAGE");
    observar_interrupcao();
    try {
        const char* raiz = std::getenv("CPPLINGS_RAIZ");
        return executar_comando({argv + 1, argv + argc}, std::filesystem::absolute(raiz ? raiz : "."));
    } catch (const Interrompido&) {
        std::cout << '\n';
        return 130;
    } catch (const std::exception& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
}

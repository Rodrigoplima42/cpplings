#include "executor.hpp"

#include "processo.hpp"
#include "texto.hpp"

#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <regex>
#include <sstream>
#include <system_error>

namespace fs = std::filesystem;
using namespace std::chrono_literals;

namespace {

constexpr Limites LIMITES_COMPILADOR{60s, 5'000'000};
constexpr Limites LIMITES_PROGRAMA{5s, 50'000};
constexpr char MARCA_DO_VIGIA = '\x01';

const std::vector<std::string> OPCOES = {
    "-std=c++20", "-g", "-no-pie",
    // Um aviso do g++ quase sempre é um erro de verdade, então aqui ele reprova. Ficam de fora os
    // que só atrapalhariam quem ainda está no meio do exercício.
    "-Wall", "-Werror", "-Wno-unused", "-Wunused-value", "-Wno-sign-compare",
    // Comportamento indefinido derruba o programa, sem precisar da biblioteca libubsan. Ponteiro
    // nulo e divisão por zero já caem sozinhos, e com um sinal que diz qual dos dois foi.
    "-fsanitize=undefined", "-fno-sanitize=null,integer-divide-by-zero", "-fsanitize-trap=undefined",
    "-D_GLIBCXX_ASSERTIONS",
    // Variável sem valor inicial sempre com o mesmo lixo, e nunca com um zero que esconde o erro.
    "-ftrivial-auto-var-init=pattern",
    "-fdiagnostics-plain-output",
};

std::string linha_do_codigo(const std::vector<std::string>& codigo, int linha) {
    return linha >= 1 && linha <= static_cast<int>(codigo.size()) ? codigo[linha - 1] : "";
}

/** Tira das mensagens o que só interessa a quem escreve a biblioteca padrão. */
std::string encurtar(std::string mensagem) {
    static const std::regex interno(R"('[^']*__[^']*' \{aka ('[^']*')\})");
    static const std::regex aka(R"( \{aka '[^']*'\})");
    static const std::regex com(R"( \[with [^\]]*\])");
    mensagem = std::regex_replace(mensagem, interno, "$1");  // entre dois nomes, fica o legível
    mensagem = std::regex_replace(mensagem, aka, "");
    mensagem = std::regex_replace(mensagem, com, "");
    texto::trocar_tudo(mensagem, "std::__cxx11::basic_string<char>", "std::string");
    texto::trocar_tudo(mensagem, "std::__cxx11::", "std::");
    return mensagem;
}

/** Lê o que o g++ e o ligador escreveram e põe cada erro na linha do exercício que o causou. */
std::vector<Erro> ler_erros(std::string saida, const fs::path& fonte) {
    static const std::regex diagnostico(R"(^(.+?):(\d+):(\d+): (fatal error|error|note): (.*)$)");
    static const std::regex origem(R"(^(.+?):(\d+):(\d+): +(?:recursively )?required .*$)");
    static const std::regex ligador(R"(^(?:.*?: )?([^:]+):(\d+):\(.*?\): ((?:undefined|multiple) .*)$)");
    static const std::regex ligador_sem_linha(R"(^.*: ((?:undefined|multiple) (?:reference|definition) .*)$)");
    static const std::regex aviso(R"( \[-(?:Werror=|W|f)([a-z0-9+-]+)=?\]$)");

    for (auto aspas : {"‘", "’", "`"}) texto::trocar_tudo(saida, aspas, "'");
    const auto codigo = texto::linhas(ler_arquivo(fonte));
    std::vector<Erro> erros;
    int linha_origem = 0, coluna_origem = 0;  // a linha do exercício que usou o template com erro
    std::smatch m;
    for (const auto& linha : texto::linhas(saida)) {
        if (std::regex_match(linha, m, origem)) {
            if (m[1] == fonte.string()) {
                linha_origem = std::stoi(m[2]);
                coluna_origem = std::stoi(m[3]);
            }
        } else if (std::regex_match(linha, m, diagnostico)) {
            bool no_exercicio = m[1] == fonte.string();
            int numero = std::stoi(m[2]), coluna = std::stoi(m[3]);
            if (m[4] == "note") {
                // Erro dentro da biblioteca: a nota às vezes é a única a citar o exercício.
                if (no_exercicio && !erros.empty() && erros.back().linha == 0) {
                    erros.back().linha = numero;
                    erros.back().coluna = coluna;
                }
                continue;
            }
            // Só repete, com detalhes da biblioteca, o "no match" que veio logo antes.
            if (!erros.empty() && m[5].str().starts_with("template constraint failure")) continue;
            Erro erro;
            erro.mensagem = m[5];
            erro.linha = no_exercicio ? numero : linha_origem;
            erro.coluna = no_exercicio ? coluna : coluna_origem;
            linha_origem = coluna_origem = 0;
            if (std::smatch nome; std::regex_search(erro.mensagem, nome, aviso)) {
                erro.aviso = nome[1];
                erro.mensagem = nome.prefix();
            }
            erro.mensagem = encurtar(erro.mensagem);
            erros.push_back(erro);
        } else if (std::regex_match(linha, m, ligador)) {
            Erro erro;
            erro.mensagem = m[3];
            if (m[1] == fonte.string()) erro.linha = std::stoi(m[2]);
            erros.push_back(erro);
        } else if (std::regex_match(linha, m, ligador_sem_linha)) {
            Erro erro;
            erro.mensagem = m[1];
            erros.push_back(erro);
        }
    }
    for (auto& erro : erros) erro.trecho = linha_do_codigo(codigo, erro.linha);
    if (erros.empty()) erros.push_back({"", texto::aparar(saida), 0, 0, ""});
    return erros;
}

/** Ignora espaços no fim das linhas e linhas em branco no fim do texto. */
std::string normalizar(const std::string& s) {
    auto linhas = texto::linhas(s);
    for (auto& linha : linhas) linha = texto::aparar_fim(linha);
    return texto::aparar_fim(texto::juntar(linhas, "\n"));
}

/** A primeira linha do exercício entre as chamadas que levaram à queda. */
int achar_linha(const std::string& enderecos, const fs::path& fonte, const fs::path& programa) {
    std::vector<std::string> comando = {"addr2line", "-e", programa.string()};
    std::istringstream leitor(enderecos);
    for (std::string endereco; leitor >> endereco;) {
        // São endereços de retorno: a chamada está um passo antes.
        std::ostringstream chamada;
        chamada << std::hex << std::stoull(endereco, nullptr, 16) - 1;
        comando.push_back(chamada.str());
    }
    const std::string prefixo = fonte.string() + ":";
    for (const auto& linha : texto::linhas(executar(comando, "/dev/null", LIMITES_COMPILADOR).saida)) {
        if (linha.starts_with(prefixo)) return std::atoi(linha.c_str() + prefixo.size());
    }
    return 0;
}

/** As verificações da libstdc++ (_GLIBCXX_ASSERTIONS) escrevem a condição que falhou e abortam. */
void reconhecer_verificacao(std::string& saida, Queda& queda) {
    static const std::regex verificacao(R"((?:^|\n)[^\n]*: Assertion '([^\n]*)' failed\.\n?)");
    std::smatch m;
    if (!std::regex_search(saida, m, verificacao)) return;
    const std::string condicao = m[1];
    if (condicao.find("size()") != std::string::npos) {
        queda.codigo = "posicao";
        queda.detalhe = "posição que não existe";
    } else if (condicao.find("empty()") != std::string::npos) {
        queda.codigo = "vazio";
        queda.detalhe = "item de uma coleção vazia";
    } else if (condicao.find("_M_is_engaged()") != std::string::npos) {
        queda.codigo = "optional-vazio";
        queda.detalhe = "valor de um optional vazio";
    } else if (condicao.find("get()") != std::string::npos) {
        queda.codigo = "nulo";
        queda.detalhe = "acesso por um ponteiro nulo";
    } else {
        queda.detalhe = "a biblioteca recusou a operação: " + condicao;
    }
    saida = m.prefix().str() + "\n" + m.suffix().str();
}

/** Separa da saída o aviso que o vigia deixa quando o programa cai (veja lib/vigia.cpp). */
std::optional<Queda> ler_queda(std::string& saida, const fs::path& fonte, const fs::path& programa) {
    auto marca = saida.rfind(MARCA_DO_VIGIA);
    if (marca == std::string::npos) return std::nullopt;
    std::string aviso = saida.substr(marca + 1);
    saida.erase(marca);

    auto fim_codigo = aviso.find('\n');
    auto fim_detalhe = aviso.rfind('\n');
    if (fim_codigo == std::string::npos || fim_detalhe <= fim_codigo) return std::nullopt;
    Queda queda;
    queda.codigo = aviso.substr(0, fim_codigo);
    queda.detalhe = encurtar(aviso.substr(fim_codigo + 1, fim_detalhe - fim_codigo - 1));
    if (queda.codigo == "abortado") reconhecer_verificacao(saida, queda);
    queda.linha = achar_linha(aviso.substr(fim_detalhe + 1), fonte, programa);
    queda.trecho = linha_do_codigo(texto::linhas(ler_arquivo(fonte)), queda.linha);
    return queda;
}

/** Apaga a pasta ao sair do escopo. */
struct PastaTemporaria {
    fs::path caminho;
    ~PastaTemporaria() {
        std::error_code ignorado;
        fs::remove_all(caminho, ignorado);
    }
};

}  // namespace

Executor::Executor(const fs::path& raiz) : lib_(raiz / "lib"), vigia_(raiz / ".cache/vigia.o") {
    std::string modelo = (fs::temp_directory_path() / "cpplings-XXXXXX").string();
    if (mkdtemp(modelo.data()) == nullptr) {
        throw std::system_error(errno, std::generic_category(), "Não consegui criar uma pasta temporária");
    }
    temporario_ = modelo;
}

Executor::~Executor() {
    std::error_code ignorado;
    fs::remove_all(temporario_, ignorado);
}

Resultado Executor::avaliar(const Exercicio& exercicio, const fs::path& fonte) {
    PastaTemporaria pasta{temporario_ / std::to_string(proximo_++)};
    fs::create_directory(pasta.caminho);
    const fs::path programa = pasta.caminho / exercicio.nome;

    std::vector<std::string> comando = {"g++"};
    comando.insert(comando.end(), OPCOES.begin(), OPCOES.end());
    comando.insert(comando.end(), {"-I" + lib_.string(), fonte.string(), vigia_.string(), "-o", programa.string()});
    Execucao compilacao = executar(comando, "/dev/null", LIMITES_COMPILADOR);
    if (!compilacao.sucesso) return NaoCompila{ler_erros(compilacao.saida, fonte)};
    return rodar(exercicio, fonte, programa);
}

Resultado Executor::rodar(const Exercicio& exercicio, const fs::path& fonte, const fs::path& programa) const {
    fs::path entrada = "/dev/null";
    if (auto texto_entrada = exercicio.entrada()) {
        entrada = programa.string() + ".entrada";
        std::ofstream(entrada) << *texto_entrada;
    }

    Execucao execucao = executar({programa.string()}, entrada, LIMITES_PROGRAMA);
    if (execucao.encerrado) return NaoTerminou{execucao.saida};
    if (!execucao.sucesso) {
        auto queda = ler_queda(execucao.saida, fonte, programa);
        return Falhou{normalizar(execucao.saida), queda};
    }
    std::string saida = normalizar(execucao.saida);
    std::string esperada = normalizar(exercicio.saida_esperada().value_or(saida));
    if (saida != esperada) return SaidaDiferente{esperada, saida};
    return Passou{saida};
}

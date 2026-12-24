#include "modo_interativo.hpp"

#include "tela.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <thread>

using namespace std::chrono_literals;

namespace {

constexpr auto INTERVALO = 200ms;
constexpr auto ESTABILIZAR = 40ms;

int minuscula(int tecla) {
    return tecla >= 'A' && tecla <= 'Z' ? std::tolower(tecla) : tecla;
}

std::string botao(const std::string& tecla, const std::string& nome) {
    return negrito("[" + tecla + "]") + " " + nome + "  ";
}

}  // namespace

void ModoInterativo::rodar(const Exercicio& inicial) {
    ir_para(inicial);
    while (true) {
        if (auto tecla = terminal_.tecla(INTERVALO)) {
            if (!tratar(*tecla)) return;
        } else if (arquivo_mudou()) {
            avaliar();
        }
    }
}

bool ModoInterativo::tratar(int tecla) {
    bool confirmou = confirmando_recomeco_ && minuscula(tecla) == 'r';
    bool estava_na_teoria = na_teoria_;
    if (tecla != Terminal::ENTER) {
        confirmando_recomeco_ = false;
        na_teoria_ = false;
        aviso_.clear();
    }
    switch (minuscula(tecla)) {
        case 'd':
            if (dicas_visiveis_ == static_cast<int>(atual_->dicas().size())) {
                aviso_ = "Essas são todas as dicas deste exercício.";
            } else {
                dicas_visiveis_++;
            }
            desenhar();
            return true;
        case 'e':
            na_teoria_ = !estava_na_teoria;
            desenhar();
            return true;
        case 'n':
            if (passou(resultado_)) return avancar();
            aviso_ = "Este ainda não passou. Para deixar para depois, aperte p.";
            desenhar();
            return true;
        case 'p':
            return avancar();
        case 'l':
            escolher_no_mapa();
            return true;
        case 'r':
            if (confirmou) {
                curso_.recomecar(*atual_);
                ir_para(*atual_);
            } else {
                confirmando_recomeco_ = true;
                aviso_ = "Isso apaga o que você escreveu neste exercício. Aperte r de novo para confirmar.";
                desenhar();
            }
            return true;
        case 't':
            confirmar_recomeco_de_tudo();
            return true;
        case 's':
        case 'q':
        case Terminal::FIM:
            return false;
        default:
            na_teoria_ = estava_na_teoria;  // a tela continua como está
            return true;
    }
}

bool ModoInterativo::avancar() {
    const Exercicio* proximo = curso_.proximo_pendente(*atual_);
    if (proximo == nullptr) {
        std::cout << '\n';
        tela::fim();
        return false;
    }
    ir_para(*proximo);
    return true;
}

void ModoInterativo::ir_para(const Exercicio& exercicio) {
    atual_ = &exercicio;
    dicas_visiveis_ = 0;
    avaliar();
}

void ModoInterativo::avaliar() {
    aviso_.clear();
    confirmando_recomeco_ = false;
    na_teoria_ = false;
    terminal_.limpar();
    tela::cabecalho(curso_, *atual_);
    std::cout << apagado("Compilando...") << std::endl;
    conteudo_ = ler_arquivo(atual_->arquivo());
    resultado_ = executor_.avaliar(*atual_, atual_->arquivo());
    if (passou(resultado_)) curso_.marcar_feito(*atual_);
    desenhar();
}

void ModoInterativo::desenhar() const {
    terminal_.limpar();
    tela::cabecalho(curso_, *atual_);
    if (na_teoria_) {
        tela::teoria(*atual_);
    } else {
        tela::resultado(resultado_);
        if (passou(resultado_)) tela::solucao(*atual_);
        if (dicas_visiveis_ > 0) tela::dicas(*atual_, resultado_, dicas_visiveis_);
    }
    if (!aviso_.empty()) std::cout << '\n' << amarelo(aviso_) << '\n';
    std::cout << '\n' << botoes() << std::endl;
}

/** Em duas linhas, para caber em 80 colunas: as do exercício e as do curso. */
std::string ModoInterativo::botoes() const {
    std::string linhas = botao("d", dicas_visiveis_ == 0 ? "dica" : "mais dica")
            + botao("e", na_teoria_ ? "voltar" : "teoria")
            + (passou(resultado_) ? botao("n", "próximo") : botao("p", "pular")) + "\n"
            + botao("l", "lista") + botao("r", "recomeçar") + botao("t", "resetar tudo") + botao("s", "sair");
    return terminal_.tecla_direta() ? linhas : linhas + apagado("(tecla + Enter)");
}

void ModoInterativo::escolher_no_mapa() {
    terminal_.limpar();
    tela::mapa(curso_, *atual_);
    std::cout << "Número do exercício + Enter para ir, ou só Enter para voltar: " << std::flush;

    auto numero = digitar(3, [](int tecla) { return tecla >= '0' && tecla <= '9'; });
    bool escolheu = numero && !numero->empty();
    const Exercicio* destino = escolheu ? curso_.por_numero(std::stoi(*numero)) : nullptr;
    if (destino != nullptr) {
        ir_para(*destino);
    } else {
        if (escolheu) aviso_ = "Não existe o exercício " + *numero + ".";
        desenhar();
    }
}

/** Pede a palavra inteira, e não só uma tecla, porque apaga o trabalho do curso todo. */
void ModoInterativo::confirmar_recomeco_de_tudo() {
    terminal_.limpar();
    tela::mapa(curso_, *atual_);
    std::cout << amarelo("Isso apaga o que você escreveu em TODOS os exercícios e volta ao primeiro.\n"
                         "Não dá para desfazer.") << "\n\n"
              << "Digite sim + Enter para confirmar, ou só Enter para voltar: " << std::flush;

    auto resposta = digitar(3, [](int tecla) { return minuscula(tecla) >= 'a' && minuscula(tecla) <= 'z'; });
    if (resposta) std::ranges::transform(*resposta, resposta->begin(), minuscula);
    if (resposta == "sim") {
        curso_.recomecar_tudo();
        ir_para(curso_.exercicios().front());
    } else {
        desenhar();
    }
}

std::optional<std::string> ModoInterativo::digitar(std::size_t limite, bool (*aceita)(int)) const {
    if (!terminal_.tecla_direta()) terminal_.tecla();  // o Enter que veio junto com a tecla do menu

    std::string digitado;
    while (true) {
        int tecla = terminal_.tecla();
        if (tecla == Terminal::ENTER) return digitado;
        if (tecla == Terminal::ESC || tecla == Terminal::FIM) return std::nullopt;
        if ((tecla == Terminal::APAGAR || tecla == '\b') && !digitado.empty()) {
            digitado.pop_back();
            ecoar("\b \b");
        } else if (digitado.size() < limite && aceita(tecla)) {
            digitado += static_cast<char>(tecla);
            ecoar(digitado.substr(digitado.size() - 1));
        }
    }
}

void ModoInterativo::ecoar(const std::string& texto) const {
    if (terminal_.tecla_direta()) std::cout << texto << std::flush;
}

/** Compara o conteúdo, e não a data, para não reavaliar quando nada mudou de fato. */
bool ModoInterativo::arquivo_mudou() const {
    auto lido = tentar_ler();
    if (!lido || *lido == conteudo_) return false;
    // O editor pode estar no meio da gravação: espera o conteúdo parar de mudar.
    while (true) {
        std::this_thread::sleep_for(ESTABILIZAR);
        auto de_novo = tentar_ler();
        if (de_novo && de_novo == lido) return true;
        lido = de_novo;
    }
}

/** Vazio se o arquivo sumiu por um instante, como quando o editor salva trocando o arquivo. */
std::optional<std::string> ModoInterativo::tentar_ler() const {
    try {
        return ler_arquivo(atual_->arquivo());
    } catch (const std::runtime_error&) {
        return std::nullopt;
    }
}

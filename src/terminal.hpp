#pragma once

#include <chrono>
#include <optional>
#include <string>

#include <termios.h>

/**
 * Lê teclas uma a uma, sem esperar o Enter. Com a entrada redirecionada, cai para o modo linha:
 * a tecla vale depois do Enter.
 */
class Terminal {
public:
    static constexpr int FIM = -1;
    static constexpr int ESC = 27;
    static constexpr int ENTER = '\n';
    static constexpr int APAGAR = 127;

    Terminal();
    ~Terminal();
    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    bool tecla_direta() const { return original_.has_value(); }

    /** A próxima tecla, ou vazio se nada foi apertado nesse tempo. */
    std::optional<int> tecla(std::chrono::milliseconds espera);
    int tecla();

    void limpar() const;

private:
    std::optional<termios> original_;
};

std::string verde(const std::string& s);
std::string vermelho(const std::string& s);
std::string amarelo(const std::string& s);
std::string magenta(const std::string& s);
std::string ciano(const std::string& s);
std::string negrito(const std::string& s);
std::string apagado(const std::string& s);

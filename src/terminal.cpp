#include "terminal.hpp"

#include "processo.hpp"

#include <cstdlib>
#include <iostream>

#include <poll.h>
#include <unistd.h>

namespace {

bool interativo() {
    static const bool valor = isatty(STDIN_FILENO) && isatty(STDOUT_FILENO);
    return valor;
}

std::string cor(const char* codigo, const std::string& s) {
    static const bool com_cor = isatty(STDOUT_FILENO) && std::getenv("NO_COLOR") == nullptr;
    return com_cor ? "\033[" + std::string(codigo) + "m" + s + "\033[0m" : s;
}

bool ha_entrada(int milissegundos) {
    pollfd espera{STDIN_FILENO, POLLIN, 0};
    return poll(&espera, 1, milissegundos) > 0;
}

int ler_byte() {
    unsigned char b = 0;
    return read(STDIN_FILENO, &b, 1) == 1 ? b : Terminal::FIM;
}

}  // namespace

Terminal::Terminal() {
    termios atual{};
    if (!interativo() || tcgetattr(STDIN_FILENO, &atual) != 0) return;
    termios direto = atual;
    direto.c_lflag &= ~static_cast<tcflag_t>(ICANON | ECHO);
    direto.c_cc[VMIN] = 1;
    direto.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &direto) == 0) original_ = atual;
}

Terminal::~Terminal() {
    if (original_) tcsetattr(STDIN_FILENO, TCSANOW, &*original_);
}

std::optional<int> Terminal::tecla(std::chrono::milliseconds espera) {
    if (interrompido()) throw Interrompido();
    std::cout.flush();
    if (!ha_entrada(static_cast<int>(espera.count()))) return std::nullopt;
    int b = ler_byte();
    if (b == ESC && ha_entrada(0)) {
        // Setas e afins chegam como ESC + letras, que não podem valer como comandos.
        while (ha_entrada(0) && ler_byte() != FIM) {}
        return std::nullopt;
    }
    return b;
}

int Terminal::tecla() {
    while (true) {
        if (auto t = tecla(std::chrono::seconds(1))) return *t;
    }
}

void Terminal::limpar() const {
    if (interativo()) std::cout << "\033[H\033[2J\033[3J";
}

std::string verde(const std::string& s) { return cor("32", s); }
std::string vermelho(const std::string& s) { return cor("31", s); }
std::string amarelo(const std::string& s) { return cor("33", s); }
std::string magenta(const std::string& s) { return cor("35", s); }
std::string ciano(const std::string& s) { return cor("36", s); }
std::string negrito(const std::string& s) { return cor("1", s); }
std::string apagado(const std::string& s) { return cor("2", s); }

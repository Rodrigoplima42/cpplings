#pragma once

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

/** Lançada quando o usuário aperta Ctrl+C, para tudo ser desfeito no caminho até o main. */
struct Interrompido : std::runtime_error {
    Interrompido() : std::runtime_error("interrompido") {}
};

/** Passa a anotar Ctrl+C e pedidos de encerramento em vez de morrer na hora. */
void observar_interrupcao();
bool interrompido();

struct Limites {
    std::chrono::seconds tempo;
    std::size_t caracteres;
};

struct Execucao {
    std::string saida;  // a comum e a de erros, juntas
    bool sucesso;       // terminou sozinho e com código 0
    bool encerrado;     // passou de um dos limites
};

/** Roda um programa até o fim, lendo a entrada do arquivo indicado. */
Execucao executar(const std::vector<std::string>& comando, const std::filesystem::path& entrada, Limites limites);

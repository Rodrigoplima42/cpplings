#pragma once

#include <string>
#include <string_view>
#include <vector>

/** Pequenas operações com texto que a biblioteca padrão não traz prontas. */
namespace texto {

std::vector<std::string> linhas(std::string_view s);
std::string juntar(const std::vector<std::string>& partes, std::string_view separador);
std::string repetir(std::string_view s, int vezes);

/** Tira espaços e quebras de linha das duas pontas. */
std::string aparar(std::string_view s);
std::string aparar_fim(std::string_view s);

/** Põe dois espaços no começo de cada linha. */
std::string recuar(std::string_view s);

void trocar_tudo(std::string& s, std::string_view de, std::string_view para);

}  // namespace texto

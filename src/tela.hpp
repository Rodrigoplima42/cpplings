#pragma once

#include "curso.hpp"
#include "resultado.hpp"

#include <filesystem>
#include <string>

/** Tudo o que é impresso na tela. */
namespace tela {

void cabecalho(const Curso& curso, const Exercicio& e);
void resultado(const Resultado& r);

/** O botão de dica: explica o erro atual e mostra as primeiras dicas do exercício. */
void dicas(const Exercicio& e, const Resultado& r, int quantas);

/** O botão de teoria: o que está por trás do exercício, sem entregar a resposta. */
void teoria(const Exercicio& e);
void solucao(const Exercicio& e);

/** Uma linha por tópico, para caber na tela. */
void mapa(const Curso& curso, const Exercicio& atual);
void lista_completa(const Curso& curso);
void fim();

/** O caminho a partir da pasta atual, quando o arquivo está dentro dela. */
std::string caminho(const std::filesystem::path& arquivo);

}  // namespace tela

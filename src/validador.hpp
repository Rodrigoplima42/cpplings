#pragma once

#include "executor.hpp"

#include <vector>

/** Para quem mexe no conteúdo: confere se todo original falha, toda solução passa e há dicas. */
bool validar(const std::vector<Exercicio>& exercicios, Executor& executor);

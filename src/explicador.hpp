#pragma once

#include "resultado.hpp"

#include <optional>
#include <string>

/** Explica em português, sem jargão, os erros mais comuns do g++ e de execução. */
std::optional<std::string> explicar(const Resultado& r);

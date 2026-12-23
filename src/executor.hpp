#pragma once

#include "exercicio.hpp"
#include "resultado.hpp"

#include <atomic>
#include <filesystem>
#include <string>
#include <vector>

/** Compila um exercício e o roda em outro processo, para que nada nele derrube o cpplings. */
class Executor {
public:
    explicit Executor(const std::filesystem::path& raiz);
    ~Executor();
    Executor(const Executor&) = delete;
    Executor& operator=(const Executor&) = delete;

    /** Pode ser chamado de várias threads ao mesmo tempo. */
    Resultado avaliar(const Exercicio& exercicio, const std::filesystem::path& fonte);

private:
    std::filesystem::path lib_;
    std::filesystem::path vigia_;
    std::filesystem::path temporario_;
    std::atomic<int> proximo_ = 0;

    Resultado rodar(const Exercicio& exercicio, const std::filesystem::path& fonte,
                    const std::filesystem::path& programa) const;
};

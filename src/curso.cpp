#include "curso.hpp"

#include "texto.hpp"

#include <algorithm>
#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

Curso::Curso(const fs::path& raiz) : arquivo_progresso_(raiz / ".progresso") {
    for (const auto& item : fs::recursive_directory_iterator(raiz / "conteudo/originais")) {
        const fs::path& p = item.path();
        if (p.extension() == ".cpp") {
            exercicios_.push_back({raiz, p.parent_path().filename().string(), p.stem().string()});
        }
    }
    std::ranges::sort(exercicios_, {}, &Exercicio::nome);
    if (exercicios_.empty()) throw std::runtime_error("Não há exercícios em conteudo/originais.");

    if (fs::exists(arquivo_progresso_)) {
        for (const auto& nome : texto::linhas(ler_arquivo(arquivo_progresso_))) feitos_.insert(nome);
    }
}

void Curso::preparar_exercicios() const {
    for (const auto& e : exercicios_) {
        if (!fs::exists(e.arquivo())) copiar_original(e);
    }
}

int Curso::total_feitos() const {
    return static_cast<int>(std::ranges::count_if(exercicios_, [this](const auto& e) { return feito(e); }));
}

void Curso::marcar_feito(const Exercicio& e) {
    if (feitos_.insert(e.nome).second) salvar();
}

void Curso::recomecar(const Exercicio& e) {
    copiar_original(e);
    if (feitos_.erase(e.nome) > 0) salvar();
}

void Curso::recomecar_tudo() {
    for (const auto& e : exercicios_) copiar_original(e);
    feitos_.clear();
    salvar();
}

const Exercicio* Curso::por_numero(int numero) const {
    auto achado = std::ranges::find(exercicios_, numero, &Exercicio::numero);
    return achado == exercicios_.end() ? nullptr : &*achado;
}

const Exercicio* Curso::primeiro_pendente() const {
    auto achado = std::ranges::find_if(exercicios_, [this](const auto& e) { return !feito(e); });
    return achado == exercicios_.end() ? nullptr : &*achado;
}

const Exercicio* Curso::proximo_pendente(const Exercicio& atual) const {
    auto achado = std::ranges::find_if(exercicios_, [&](const auto& e) {
        return e.numero() > atual.numero() && !feito(e);
    });
    return achado == exercicios_.end() ? primeiro_pendente() : &*achado;
}

void Curso::copiar_original(const Exercicio& e) const {
    fs::create_directories(e.arquivo().parent_path());
    fs::copy_file(e.original(), e.arquivo(), fs::copy_options::overwrite_existing);
}

void Curso::salvar() const {
    std::ofstream escritor(arquivo_progresso_);
    for (const auto& nome : feitos_) escritor << nome << '\n';
    if (!escritor.flush()) throw std::runtime_error("Não consegui salvar o progresso.");
}

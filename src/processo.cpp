#include "processo.hpp"

#include <cerrno>
#include <csignal>
#include <system_error>

#include <fcntl.h>
#include <poll.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {

volatile std::sig_atomic_t sinal_recebido = 0;

/** Fecha o descritor sozinho. */
struct Descritor {
    int fd = -1;
    Descritor() = default;
    Descritor(const Descritor&) = delete;
    Descritor& operator=(const Descritor&) = delete;
    ~Descritor() { fechar(); }
    void fechar() {
        if (fd >= 0) close(fd);
        fd = -1;
    }
};

pid_t iniciar(const std::vector<std::string>& comando, const std::filesystem::path& entrada, int saida) {
    std::vector<char*> argumentos;
    for (const auto& a : comando) argumentos.push_back(const_cast<char*>(a.c_str()));
    argumentos.push_back(nullptr);

    posix_spawn_file_actions_t acoes;
    posix_spawn_file_actions_init(&acoes);
    posix_spawn_file_actions_addopen(&acoes, STDIN_FILENO, entrada.c_str(), O_RDONLY, 0);
    posix_spawn_file_actions_adddup2(&acoes, saida, STDOUT_FILENO);
    posix_spawn_file_actions_adddup2(&acoes, saida, STDERR_FILENO);
    pid_t pid = 0;
    int erro = posix_spawnp(&pid, argumentos[0], &acoes, nullptr, argumentos.data(), environ);
    posix_spawn_file_actions_destroy(&acoes);
    if (erro != 0) throw std::system_error(erro, std::generic_category(), "Não consegui rodar " + comando[0]);
    return pid;
}

}  // namespace

void observar_interrupcao() {
    struct sigaction acao{};
    acao.sa_handler = [](int sinal) { sinal_recebido = sinal; };  // sem SA_RESTART, para acordar o poll
    for (int sinal : {SIGINT, SIGTERM, SIGHUP}) sigaction(sinal, &acao, nullptr);
}

bool interrompido() {
    return sinal_recebido != 0;
}

Execucao executar(const std::vector<std::string>& comando, const std::filesystem::path& entrada, Limites limites) {
    int pontas[2];
    if (pipe2(pontas, O_CLOEXEC) != 0) throw std::system_error(errno, std::generic_category(), "pipe");
    Descritor leitura, escrita;
    leitura.fd = pontas[0];
    escrita.fd = pontas[1];

    pid_t pid = iniciar(comando, entrada, escrita.fd);
    escrita.fechar();  // senão a leitura nunca chegaria ao fim

    using Relogio = std::chrono::steady_clock;
    const auto prazo = Relogio::now() + limites.tempo;
    Execucao resultado{"", false, false};
    char pedaco[4096];
    while (true) {
        auto resta = std::chrono::duration_cast<std::chrono::milliseconds>(prazo - Relogio::now()).count();
        if (resta <= 0 || resultado.saida.size() > limites.caracteres) {
            resultado.encerrado = true;
            break;
        }
        if (interrompido()) break;
        pollfd espera{leitura.fd, POLLIN, 0};
        if (poll(&espera, 1, static_cast<int>(resta)) <= 0) continue;
        ssize_t lidos = read(leitura.fd, pedaco, sizeof pedaco);
        if (lidos == 0) break;
        if (lidos > 0) resultado.saida.append(pedaco, lidos);
    }

    if (resultado.encerrado || interrompido()) kill(pid, SIGKILL);
    int estado = 0;
    while (waitpid(pid, &estado, 0) < 0 && errno == EINTR) {}
    if (interrompido()) throw Interrompido();
    resultado.sucesso = !resultado.encerrado && WIFEXITED(estado) && WEXITSTATUS(estado) == 0;
    return resultado;
}

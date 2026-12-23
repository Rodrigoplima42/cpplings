// Ligado a todo exercício. Em C++, usar memória errada quase nunca dá uma mensagem útil, e às vezes
// parece até funcionar. O vigia troca o new e o delete por versões que fazem esses erros derrubarem
// o programa sempre, e conta ao cpplings o que aconteceu e onde.
//
// Cada new recebe páginas de memória só dele, encostado no fim delas, com uma página proibida em
// seguida. O delete proíbe as páginas em vez de reaproveitá-las. É caro demais para um programa de
// verdade, mas não exige instalar nada, ao contrário do -fsanitize=address. Não cobre threads.

#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <new>
#include <string>

#include <cxxabi.h>
#include <execinfo.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <ucontext.h>
#include <unistd.h>

extern "C" char __executable_start, etext;  // criados pelo ligador: os limites do código do programa

namespace {

constexpr int SAIDA_DE_QUEDA = 99;
constexpr int MAX_QUADROS = 32;
constexpr int MAX_BLOCOS = 30'000;
constexpr std::size_t LIMITE_MEMORIA = 256u << 20;

struct Bloco {
    char* base;
    std::size_t mapeado;  // sem contar a página proibida
    char* inicio;
    std::size_t tamanho;
    bool vetor;
    bool vivo;
    int total_quadros;
    void* quadros[MAX_QUADROS];
};

Bloco blocos[MAX_BLOCOS];
int total_blocos = 0;
std::size_t em_uso = 0;
char* topo_da_pilha = nullptr;

/** Avisa o cpplings (veja ler_queda em executor.cpp) e encerra. O \x01 separa o aviso da saída. */
[[noreturn]] void cair(const char* codigo, const char* detalhe, void* const* quadros, int total) {
    char aviso[4096];
    int n = std::snprintf(aviso, sizeof aviso, "\n\x01%s\n%.1500s\n", codigo, detalhe);
    for (int i = 0; i < total; i++) {
        n += std::snprintf(aviso + n, sizeof aviso - n, "%p ", quadros[i]);
    }
    if (write(STDOUT_FILENO, aviso, n) < 0) _exit(SAIDA_DE_QUEDA + 1);
    _exit(SAIDA_DE_QUEDA);
}

[[noreturn]] void cair(const char* codigo, const char* detalhe) {
    void* quadros[MAX_QUADROS];
    cair(codigo, detalhe, quadros, backtrace(quadros, MAX_QUADROS));
}

void* alocar(std::size_t tamanho, bool vetor, void* chamador) {
    if (total_blocos == MAX_BLOCOS || tamanho > LIMITE_MEMORIA - em_uso) throw std::bad_alloc();

    const std::size_t pagina = getpagesize();
    std::size_t mapeado = (tamanho + pagina - 1) / pagina * pagina;
    if (mapeado == 0) mapeado = pagina;
    void* mapa = mmap(nullptr, mapeado + pagina, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mapa == MAP_FAILED || mprotect(mapa, mapeado, PROT_READ | PROT_WRITE) != 0) throw std::bad_alloc();

    // O tamanho pedido já é múltiplo do alinhamento do tipo, então dá para encostar no fim exato.
    // O código otimizado da libstdc++ conta com 16 bytes de alinhamento, e recebe isso.
    bool do_exercicio = chamador >= &__executable_start && chamador < &etext;
    std::size_t ocupado = do_exercicio ? tamanho : (tamanho + 15) / 16 * 16;

    Bloco& b = blocos[total_blocos++];
    b.base = static_cast<char*>(mapa);
    b.mapeado = mapeado;
    b.inicio = b.base + mapeado - ocupado;
    b.tamanho = tamanho;
    b.vetor = vetor;
    b.vivo = true;
    b.total_quadros = backtrace(b.quadros, MAX_QUADROS);
    em_uso += tamanho;
    std::memset(b.inicio, 0xBE, tamanho);  // lixo visível, para um valor esquecido não parecer zero
    return b.inicio;
}

void liberar(void* ponteiro, bool vetor) {
    if (ponteiro == nullptr) return;
    int i = total_blocos - 1;
    while (i >= 0 && blocos[i].inicio != ponteiro) i--;
    if (i < 0) cair("delete-invalido", "delete em um endereço que não veio de um new");
    Bloco& b = blocos[i];
    if (!b.vivo) cair("delete-duplo", "delete pela segunda vez no mesmo endereço");
    if (b.vetor != vetor) {
        cair("delete-trocado", vetor ? "delete[] em algo criado com new" : "delete em algo criado com new[]");
    }
    b.vivo = false;
    em_uso -= b.tamanho;
    madvise(b.base, b.mapeado, MADV_DONTNEED);
    mprotect(b.base, b.mapeado, PROT_NONE);
}

bool na_pilha(const char* endereco) {
    rlimit limite{};
    getrlimit(RLIMIT_STACK, &limite);
    std::size_t tamanho = limite.rlim_cur == RLIM_INFINITY ? 8u << 20 : limite.rlim_cur;
    return endereco < topo_da_pilha && endereco > topo_da_pilha - tamanho - (1u << 20);
}

void* instrucao_atual([[maybe_unused]] void* contexto) {
#if defined(__x86_64__)
    return reinterpret_cast<void*>(static_cast<ucontext_t*>(contexto)->uc_mcontext.gregs[REG_RIP]);
#elif defined(__aarch64__)
    return reinterpret_cast<void*>(static_cast<ucontext_t*>(contexto)->uc_mcontext.pc);
#else
    return nullptr;
#endif
}

void ao_receber_sinal(int sinal, siginfo_t* info, void* contexto) {
    void* quadros[MAX_QUADROS];
    int total = backtrace(quadros, MAX_QUADROS);
    // Os outros quadros são endereços de retorno, um passo à frente da chamada, e o cpplings desconta
    // esse passo. O da instrução que falhou é exato, então soma o passo aqui.
    void* falhou = instrucao_atual(contexto);
    for (int i = 0; i < total; i++) {
        if (quadros[i] == falhou) quadros[i] = static_cast<char*>(quadros[i]) + 1;
    }

    if (sinal == SIGABRT) cair("abortado", "o programa foi abortado", quadros, total);
    if (sinal == SIGFPE) cair("divisao-por-zero", "divisão inteira por zero", quadros, total);
    if (sinal == SIGILL || sinal == SIGTRAP) cair("indefinido", "comportamento indefinido", quadros, total);

    auto endereco = static_cast<char*>(info->si_addr);
    if (reinterpret_cast<std::uintptr_t>(endereco) < 65'536) {
        cair("nulo", "acesso por um ponteiro nulo", quadros, total);
    }
    if (na_pilha(endereco)) cair("pilha", "as chamadas de função encheram a pilha", quadros, total);
    for (int i = 0; i < total_blocos; i++) {
        const Bloco& b = blocos[i];
        if (endereco < b.base || endereco >= b.base + b.mapeado + getpagesize()) continue;
        if (b.vivo) cair("fora-do-bloco", "acesso além do fim da memória pedida com new", quadros, total);
        cair("depois-do-delete", "uso de memória que já foi devolvida", quadros, total);
    }
    cair("endereco-invalido", "acesso a um endereço de memória inválido", quadros, total);
}

[[noreturn]] void ao_terminar() {
    const std::type_info* tipo = abi::__cxa_current_exception_type();
    if (tipo == nullptr) cair("abortado", "o programa foi abortado");
    char* nome = abi::__cxa_demangle(tipo->name(), nullptr, nullptr, nullptr);
    static char detalhe[1500];
    try {
        throw;
    } catch (const std::exception& e) {
        std::snprintf(detalhe, sizeof detalhe, "%s: %s", nome, e.what());
    } catch (...) {
        std::snprintf(detalhe, sizeof detalhe, "%s", nome);
    }
    cair("excecao", detalhe);
}

[[gnu::constructor]] void preparar() {
    char aqui;
    topo_da_pilha = &aqui + 65'536;
    std::setvbuf(stdout, nullptr, _IONBF, 0);  // para nada do que foi impresso se perder em uma queda

    static char pilha_reserva[65'536];  // sem ela, não haveria onde tratar o estouro da pilha comum
    stack_t reserva{};
    reserva.ss_sp = pilha_reserva;
    reserva.ss_size = sizeof pilha_reserva;
    sigaltstack(&reserva, nullptr);

    struct sigaction acao{};
    acao.sa_sigaction = ao_receber_sinal;
    acao.sa_flags = SA_SIGINFO | SA_ONSTACK;
    for (int sinal : {SIGSEGV, SIGBUS, SIGILL, SIGTRAP, SIGFPE, SIGABRT}) sigaction(sinal, &acao, nullptr);
    std::set_terminate(ao_terminar);

    void* aquecimento[1];
    backtrace(aquecimento, 1);  // a primeira chamada carrega uma biblioteca, e isso não pode ser em um sinal
}

/** Roda depois do main e dos destrutores globais: o que sobrou vivo ninguém mais vai devolver. */
[[gnu::destructor]] void conferir_vazamentos() {
    int vivos = 0;
    const Bloco* primeiro = nullptr;
    for (int i = 0; i < total_blocos; i++) {
        if (!blocos[i].vivo) continue;
        if (primeiro == nullptr) primeiro = &blocos[i];
        vivos++;
    }
    if (primeiro == nullptr) return;
    char detalhe[128];
    std::snprintf(detalhe, sizeof detalhe, "memória pedida aqui e nunca devolvida (%d new sem delete)", vivos);
    cair("vazamento", detalhe, primeiro->quadros, primeiro->total_quadros);
}

}  // namespace

void* operator new(std::size_t tamanho) { return alocar(tamanho, false, __builtin_return_address(0)); }
void* operator new[](std::size_t tamanho) { return alocar(tamanho, true, __builtin_return_address(0)); }
void operator delete(void* ponteiro) noexcept { liberar(ponteiro, false); }
void operator delete[](void* ponteiro) noexcept { liberar(ponteiro, true); }
void operator delete(void* ponteiro, std::size_t) noexcept { liberar(ponteiro, false); }
void operator delete[](void* ponteiro, std::size_t) noexcept { liberar(ponteiro, true); }

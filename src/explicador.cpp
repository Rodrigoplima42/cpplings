#include "explicador.hpp"

#include <algorithm>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using Tabela = std::vector<std::pair<std::string_view, std::string_view>>;

constexpr std::string_view TIPOS_NAO_COMBINAM =
        "Os tipos não combinam: um valor de um tipo foi parar onde o C++ esperava outro. A\n"
        "mensagem diz primeiro o tipo que chegou e depois o tipo esperado.";
constexpr std::string_view NOME_DESCONHECIDO =
        "O C++ não conhece esse nome neste ponto. Causas comuns: foi digitado diferente\n"
        "(maiúsculas e minúsculas contam), faltou o std::, só é declarado mais abaixo ou só\n"
        "existe dentro de outro bloco { }.";
constexpr std::string_view JA_EXISTE =
        "Já existe algo com esse nome neste mesmo lugar. Para mudar o valor de uma variável,\n"
        "não repita o tipo.";
constexpr std::string_view ARGUMENTOS_ERRADOS =
        "A função ou o construtor não aceita esses argumentos. Compare a quantidade, a ordem e\n"
        "os tipos do que você passou com o que ela pede.";
constexpr std::string_view INACESSIVEL =
        "Isso é privado: só o código da própria classe pode usar. Ou falta um public: na classe\n"
        "(ou na herança), ou existe um método público que faz o que você quer.";
constexpr std::string_view SEM_OBJETO =
        "Isso pertence a cada objeto, mas está sendo usado sem objeto nenhum. Ou use por meio de\n"
        "um objeto, ou declare como static.";
constexpr std::string_view FUNCAO_ACABOU =
        "As variáveis de uma função somem quando ela termina. Quem recebesse esse endereço\n"
        "ficaria apontando para algo que não existe mais.";
constexpr std::string_view MEMORIA_DEVOLVIDA =
        "Essa memória já foi devolvida com delete, e não pode mais ser usada. O último uso tem\n"
        "que vir antes do delete.";
constexpr std::string_view NEW_COM_DELETE =
        "O que vem de new é devolvido com delete, e o que vem de new[] é devolvido com delete[].\n"
        "Aqui os dois estão misturados.";
constexpr std::string_view SEM_VALOR =
        "A variável foi criada sem nenhum valor e já está sendo lida. O C++ não começa em zero\n"
        "sozinho: o que está lá é lixo.";

/** Avisos do g++ que aqui reprovam, pelo nome da opção. */
const Tabela AVISOS = {
    {"uninitialized", SEM_VALOR},
    {"maybe-uninitialized", SEM_VALOR},
    {"overflow",
     "O número não cabe no tipo da variável. Um int vai até cerca de 2 bilhões."},
    {"narrowing",
     "O valor não cabe no tipo sem perder um pedaço, e as chaves { } não deixam isso acontecer\n"
     "em silêncio. Mude o tipo ou o valor."},
    {"parentheses",
     "O compilador desconfiou desta condição. O caso típico é usar =, que guarda um valor, onde\n"
     "deveria estar ==, que compara."},
    {"misleading-indentation",
     "O recuo faz parecer que mais de uma linha pertence ao if (ou ao laço), mas sem chaves só\n"
     "a primeira pertence."},
    {"return-type",
     "A função prometeu devolver um valor, mas há um caminho que chega ao fim sem passar por\n"
     "um return."},
    {"return-local-addr", FUNCAO_ACABOU},
    {"dangling-pointer", FUNCAO_ACABOU},
    {"dangling-reference",
     "Essa referência aponta para um valor temporário, que some no fim da linha. Guarde uma\n"
     "cópia: tire o &."},
    {"delete-non-virtual-dtor",
     "Um delete por um ponteiro para a classe mãe só chama o destrutor da filha se o destrutor\n"
     "da mãe for virtual."},
    {"switch",
     "O switch não trata todas as opções do enum. A mensagem diz qual ficou de fora."},
    {"unused-value",
     "Essa conta é feita e o resultado é jogado fora. Talvez você quisesse guardar o valor (=),\n"
     "imprimir ou chamar uma função."},
    {"unused-result",
     "Essa função devolve um valor que não deveria ser ignorado. Guarde ou use o resultado."},
    {"infinite-recursion",
     "Essa função chama a si mesma em todos os caminhos, então nunca terminaria. Falta um caso\n"
     "que devolva um valor sem chamar de novo."},
    {"reorder",
     "Os atributos nascem na ordem em que a classe os declara, e não na ordem da lista de\n"
     "inicialização. Deixe as duas iguais."},
    {"use-after-free", MEMORIA_DEVOLVIDA},
    {"mismatched-new-delete", NEW_COM_DELETE},
    {"array-bounds",
     "Essa posição não existe. As posições começam em 0, então a última é o tamanho menos 1."},
    {"div-by-zero", "Não dá para dividir um número inteiro por zero."},
};

/** Trechos das mensagens do g++. Vale o primeiro que aparecer, então os específicos vêm antes. */
const Tabela MENSAGENS = {
    // Escrita
    {"after struct definition", "A definição de um struct termina com ponto e vírgula depois da chave: };"},
    {"after class definition", "A definição de uma class termina com ponto e vírgula depois da chave: };"},
    {"expected ';'",
     "O C++ esperava que a instrução acabasse aqui. Quase sempre falta um ponto e vírgula, e às\n"
     "vezes no fim da linha de cima."},
    {"expected '}' at end of input", "O arquivo acabou antes da hora. Quase sempre falta fechar uma chave }."},
    {"missing terminating", "Umas aspas foram abertas e não foram fechadas na mesma linha."},
    {"extended character", "Há um símbolo que o C++ não entende, como aspas curvas copiadas de um site."},
    {"stray '", "Há um símbolo que o C++ não entende, como aspas curvas copiadas de um site."},
    {"function-definition is not allowed here",
     "Uma função não pode ser escrita dentro de outra. Veja se a chave } da função anterior\n"
     "está no lugar."},
    {"'else' without a previous 'if'", "Esse else ficou sem par. Veja se as chaves do if fecham no lugar certo."},
    {"statement not within", "break e continue só valem dentro de um laço (e o break, também em um switch)."},
    {"No such file or directory", "Não existe nada com esse nome para incluir. Confira a grafia do #include."},

    // Nomes
    {"is not a member of 'std'",
     "A biblioteca padrão não tem esse nome, ou a parte dela onde ele mora não foi incluída.\n"
     "Confira a grafia e os #include no topo do arquivo."},
    {"was not declared", NOME_DESCONHECIDO},
    {"has not been declared", NOME_DESCONHECIDO},
    {"does not name a type",
     "O C++ esperava um tipo e achou um nome que não conhece. Pode ser um erro de grafia, a\n"
     "falta do std:: ou código solto fora de uma função."},
    {"redeclaration of", JA_EXISTE},
    {"redefinition of", JA_EXISTE},
    {"conflicting declaration", JA_EXISTE},
    {"cannot be overloaded", JA_EXISTE},
    {"has no member named",
     "Esse tipo não tem nada com esse nome. Confira a grafia ou procure o método certo para\n"
     "esse tipo."},

    // Valores e tipos
    {"read-only", "Isso é const: recebe um valor ao nascer e nunca mais muda."},
    {"has no initializer",
     "Com auto, o C++ descobre o tipo olhando o valor. Sem um valor na mesma linha, ele não\n"
     "tem de onde tirar o tipo."},
    {"declared as reference but not initialized",
     "Uma referência é outro nome para algo que já existe, então precisa saber para quê no\n"
     "momento em que nasce."},
    {"too many initializers", "Há mais valores entre as chaves do que cabem no tamanho declarado."},
    {"invalid conversion from 'const char*' to",
     "Um texto entre aspas duplas foi parar onde cabia outra coisa. Se era para ser um único\n"
     "caractere, use aspas simples."},
    {"invalid conversion from 'int' to 'int*'",
     "Um ponteiro guarda um endereço, e chegou um número comum. Use & para pegar o endereço de\n"
     "uma variável, e * para mexer no valor que está nele."},
    {"to non-scalar type 'std::unique_ptr",
     "Um unique_ptr não aceita um ponteiro comum com =. Crie o objeto com std::make_unique."},
    {"os dois valores são de tipos que não dá para comparar",
     "O teste compara o seu valor com o esperado, mas eles são de tipos muito diferentes. Veja\n"
     "o tipo da sua variável."},
    {"invalid conversion", TIPOS_NAO_COMBINAM},
    {"cannot convert", TIPOS_NAO_COMBINAM},
    {"could not convert", TIPOS_NAO_COMBINAM},
    {"conversion from", TIPOS_NAO_COMBINAM},
    {"cannot bind non-const lvalue reference",
     "Uma referência comum serve para mudar uma variável, e aqui chegou um valor solto, que não\n"
     "é variável nenhuma. Se a função só lê, use uma referência const."},
    {"lvalue required", "Do lado esquerdo do = precisa estar algo que possa receber um valor, como uma variável."},

    // Operadores
    {"no match for 'operator<<' in 'std::cin", "O cin lê com >>. As setas apontam para onde o valor vai: a variável."},
    {"no match for 'operator>>' in 'std::cout", "O cout imprime com <<. As setas apontam para onde o valor vai: a tela."},
    {"no match for 'operator",
     "Esse operador não funciona com esses tipos. Confira se é o operador certo e de que tipo é\n"
     "cada lado. Em um tipo seu, o operador só existe se você o escrever."},
    {"invalid operands",
     "Esse operador não funciona com esses tipos. Se são dois textos entre aspas, transforme o\n"
     "primeiro em std::string."},

    // Ponteiros
    {"which is of pointer type", "Isso é um ponteiro, e não o objeto. Para chegar ao objeto, use -> no lugar do ponto."},
    {"base operand of '->'", "Isso é um objeto, e não um ponteiro. Use ponto no lugar da seta."},
    {"invalid type argument of unary '*'", "O * serve para chegar ao valor de um ponteiro, e isso não é um ponteiro."},

    // Funções
    {"too many arguments", "Você passou mais argumentos do que a função recebe."},
    {"too few arguments", "Faltou passar algum argumento que a função pede."},
    {"no matching function", ARGUMENTOS_ERRADOS},
    {"return-statement with", "O return não combina com o tipo de retorno da função. Uma função void não devolve valor."},
    {"void value not ignored", "Você está usando o resultado de uma função void, ou seja, que não devolve nada."},
    {"invalid use of void", "Você está usando o resultado de uma função void, ou seja, que não devolve nada."},
    {"is not captured", "A lambda usa uma variável de fora. Diga qual é ela entre os colchetes: [variavel]."},

    // Classes
    {"is private within", INACESSIVEL},
    {"is protected within", INACESSIVEL},
    {"is inaccessible within", INACESSIVEL},
    {"is not an accessible base", INACESSIVEL},
    {"uninitialized const member",
     "Um atributo const recebe o valor no momento em que nasce, e isso só dá para fazer na\n"
     "lista de inicialização do construtor."},
    {"uninitialized reference member",
     "Um atributo que é referência recebe o dono no momento em que nasce, e isso só dá para\n"
     "fazer na lista de inicialização do construtor."},
    {"discards qualifiers",
     "O objeto é const, mas o método não prometeu deixá-lo como está. Um método que só lê leva\n"
     "const depois dos parênteses."},
    {"invalid use of non-static", SEM_OBJETO},
    {"without object", SEM_OBJETO},
    {"but does not override",
     "O override avisa que o método substitui um da classe mãe, mas a mãe não tem nenhum\n"
     "método virtual igual a esse. Compare o nome, os parâmetros e o const."},
    {"abstract type",
     "Essa classe ainda tem um método sem corpo (= 0), então não dá para criar objetos dela.\n"
     "Falta escrever esse método."},
    {"use of deleted function",
     "Essa operação é proibida para esse tipo. O caso típico é copiar um unique_ptr, que só\n"
     "pode ser movido."},

    // Templates
    {"is not a template", "Você passou um tipo entre < >, mas esse nome não foi declarado como template."},
    {"template argument", "Os tipos entre < > não combinam com os que o template pede."},
    {"template parameter", "Os tipos entre < > não combinam com os que o template pede."},

    // Ligador
    {"undefined reference to 'main'", "Todo programa precisa de uma função main, e não há nenhuma."},
    {"undefined reference to 'vtable",
     "Um método virtual foi anunciado na classe, mas ninguém escreveu o corpo dele."},
    {"undefined reference",
     "O código compilou, mas na hora de juntar as partes faltou uma. Essa função foi anunciada\n"
     "e usada, só que ninguém escreveu o corpo dela."},
    {"multiple definition", "A mesma função foi escrita mais de uma vez."},

    // Se nada acima serviu
    {"expected",
     "O compilador esperava outro símbolo nesse ponto. Olhe um pouco antes de onde ele aponta:\n"
     "costuma faltar ou sobrar algo como ; ) } ou um nome."},
};

/** Os códigos vêm de lib/vigia.cpp e de reconhecer_verificacao, em executor.cpp. */
const Tabela QUEDAS = {
    {"posicao",
     "Você pediu uma posição que não existe. As posições começam em 0, então a última é o\n"
     "tamanho menos 1. Uma coleção vazia não tem nenhuma."},
    {"vazio", "Você pediu ou tirou um item de uma coleção que está vazia."},
    {"optional-vazio",
     "Você usou * em um optional que não guarda valor nenhum. Confira antes ou use value_or."},
    {"nulo",
     "Você usou um ponteiro que vale nullptr, ou seja, que não aponta para objeto nenhum.\n"
     "Confira antes de usar."},
    {"indefinido",
     "O programa fez algo para o qual o C++ não define um resultado. As causas mais comuns são\n"
     "uma conta que não cabe em um int e uma posição fora de um array. Em um programa comum,\n"
     "isso poderia passar despercebido e dar um valor absurdo."},
    {"divisao-por-zero", "Não dá para dividir um número inteiro por zero, nem com / nem com %."},
    {"pilha",
     "Uma função ficou chamando a si mesma até acabar o espaço reservado para as chamadas, a\n"
     "pilha. Confira o caso que deveria parar."},
    {"fora-do-bloco",
     "O programa passou do fim da memória que pediu com new. A última posição é o tamanho\n"
     "menos 1."},
    {"depois-do-delete", MEMORIA_DEVOLVIDA},
    {"delete-duplo", "Cada new pede um delete, e um só. Essa memória já tinha sido devolvida."},
    {"delete-invalido", "Só dá para usar delete no que veio de um new. As outras variáveis somem sozinhas."},
    {"delete-trocado", NEW_COM_DELETE},
    {"vazamento",
     "O programa pediu memória com new e terminou sem devolvê-la. Cada new precisa de um\n"
     "delete, e cada new[] precisa de um delete[]."},
    {"endereco-invalido",
     "O programa usou um endereço que não é dele. Costuma ser um ponteiro sem valor inicial ou\n"
     "que aponta para algo que já sumiu."},
    {"abortado", "O programa desistiu no meio, porque algo que nunca deveria acontecer aconteceu."},
};

const Tabela EXCECOES = {
    {"std::out_of_range",
     "O programa pediu uma posição ou chave que não existe, e a função usada lança uma exceção\n"
     "nesse caso. Ninguém a tratou."},
    {"std::bad_alloc",
     "A memória acabou. Costuma ser uma lista que cresce dentro de um laço sem fim."},
    {"std::invalid_argument",
     "Uma função recusou o valor que recebeu. No caso de std::stoi, o texto não é um número."},
    {"std::logic_error", "Uma função foi usada de um jeito que não faz sentido, como criar um texto com nullptr."},
    {"",
     "Uma exceção foi lançada e nenhum catch a tratou, então o programa morreu. A mensagem diz\n"
     "o tipo dela."},
};

template <class Criterio>
std::optional<std::string> procurar(const Tabela& tabela, Criterio criterio) {
    auto achado = std::ranges::find_if(tabela, criterio, &Tabela::value_type::first);
    return achado == tabela.end() ? std::nullopt : std::optional(std::string(achado->second));
}

std::optional<std::string> explicar_erro(const Erro& e) {
    auto por_mensagem = [&](std::string_view trecho) { return e.mensagem.find(trecho) != std::string::npos; };
    if (e.aviso.empty()) return procurar(MENSAGENS, por_mensagem);
    if (auto texto = procurar(AVISOS, [&](std::string_view nome) { return nome == e.aviso; })) return texto;
    if (auto texto = procurar(MENSAGENS, por_mensagem)) return texto;
    return "Isto é um aviso: o g++ aceitaria o código, mas achou algo suspeito nesta linha. Aqui no\n"
           "cpplings os avisos também reprovam, porque quase sempre apontam um erro de verdade.";
}

/** É o primeiro erro, a não ser que haja um símbolo errado na mesma linha: aí o primeiro é consequência. */
const Erro& causa_provavel(const std::vector<Erro>& erros) {
    auto achado = std::ranges::find_if(erros, [&](const Erro& e) {
        return e.linha == erros.front().linha && e.mensagem.starts_with("expected");
    });
    return achado == erros.end() ? erros.front() : *achado;
}

std::optional<std::string> explicar_queda(const Queda& q) {
    if (q.codigo == "excecao") {
        return procurar(EXCECOES, [&](std::string_view tipo) { return q.detalhe.starts_with(tipo); });
    }
    return procurar(QUEDAS, [&](std::string_view codigo) { return codigo == q.codigo; });
}

}  // namespace

std::optional<std::string> explicar(const Resultado& r) {
    return std::visit(Casos{
        [](const NaoCompila& n) { return explicar_erro(causa_provavel(n.erros)); },
        [](const Falhou& f) { return f.queda ? explicar_queda(*f.queda) : std::nullopt; },
        [](const NaoTerminou&) {
            return std::optional<std::string>(
                    "O programa não parou sozinho e precisei encerrá-lo. Procure um laço cuja condição\n"
                    "nunca fica falsa.");
        },
        [](const auto&) { return std::optional<std::string>(); },
    }, r);
}

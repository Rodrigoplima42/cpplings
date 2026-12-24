<p align="center">
  <img src="logo.svg" alt="cpplings" width="450">
</p>

100 exercícios curtos para aprender o básico de C++. Cada um é um programa
quebrado ou incompleto: você conserta, salva e vê o resultado na hora.

> [!IMPORTANT]
> - **Tudo aqui foi gerado por IA:** o código, os exercícios, as soluções, as
>   dicas, a teoria, a logo e este texto, com o Claude Code, da Anthropic. Pode
>   haver erros.
> - **Só funciona em Linux.**
> - **Inspirado no [rustlings](https://github.com/rust-lang/rustlings)**, os exercícios
>   de Rust que deram origem à ideia. Este projeto não é oficial nem tem ligação
>   com ele.

Precisa do GCC (`g++`) 13 ou mais novo. Não há mais nada para
instalar. Os exercícios usam C++20.

## Como usar

```sh
git clone https://github.com/Rodrigoplima42/cpplings.git
cd cpplings
./cpplings
```

Deixe o programa aberto em um terminal e edite, no seu editor, o arquivo que
ele indicar dentro de `exercicios/`. A cada vez que você salva, ele compila e
roda de novo. Na primeira vez, ele leva alguns segundos para compilar a si
mesmo.

A pasta `exercicios/` é criada na primeira vez que você roda. Ela e o seu
progresso ficam só no seu computador: o git ignora os dois.

| Tecla | O que faz |
|-------|-----------|
| `d` | **Dica.** Explica em português o erro atual e mostra uma dica. Aperte de novo para a próxima, cada vez mais direta |
| `e` | **Teoria.** Explica o que está por trás do exercício, com outro exemplo e os enganos mais comuns. Aperte de novo para voltar |
| `n` | Vai para o próximo, depois que o exercício passa |
| `p` | Pula o exercício e deixa para depois |
| `l` | Mostra o progresso e permite ir para qualquer exercício |
| `r` | Recomeça o exercício do zero (pede confirmação) |
| `t` | Reseta tudo: devolve todos os exercícios ao original e zera o progresso (pede para digitar `sim`) |
| `s` | Sai. O progresso fica salvo |

Também há comandos avulsos, como `./cpplings rodar 12`, `./cpplings dica 12` e
`./cpplings teoria 12`. Veja todos com `./cpplings ajuda`.

## O que ele reprova além do normal

Em C++, muito programa errado compila e parece funcionar. O cpplings é mais
rigoroso do que o `g++` sozinho:

- **Avisos reprovam.** Os que importam, como variável sem valor inicial ou
  função sem `return`, contam como erro.
- **Memória é vigiada.** `new` sem `delete`, uso depois do `delete`, ponteiro
  nulo e posição que não existe derrubam o programa, com a linha do problema.
- **Comportamento indefinido também derruba**, como uma conta que não cabe em
  um `int`.

## Temas

| Exercícios | Tema |
|-----------|------|
| 1 a 5 | Primeiros passos |
| 6 a 15 | Variáveis e tipos |
| 16 a 22 | Operadores |
| 23 a 28 | Condicionais |
| 29 a 34 | Laços |
| 35 a 43 | Funções |
| 44 a 51 | Strings e leitura do teclado |
| 52 a 59 | Arrays e vectors |
| 60 a 66 | Referências, ponteiros, `new` e `delete` |
| 67 a 76 | Classes e objetos |
| 77 a 82 | Herança |
| 83 a 86 | Ponteiros inteligentes |
| 87 a 92 | Coleções |
| 93 a 95 | Enums e templates |
| 96 a 97 | Exceções |
| 98 a 99 | Lambdas e algoritmos |
| 100 | Desafio final |

## Como mexer no conteúdo

- `conteudo/originais`: os exercícios como o aluno os recebe. São copiados para
  `exercicios/`, e só o que ainda não existe lá é copiado.
- `conteudo/solucoes`: uma solução para cada exercício.
- `conteudo/dicas`: as dicas, da mais leve à mais direta, separadas por `~`.
- `conteudo/teoria`: a teoria de cada exercício. A primeira linha é o título, e as
  linhas recuadas com 4 espaços são código.
- `lib/teste.hpp`: as verificações que os exercícios usam.
- `lib/vigia.cpp`: o que pega os erros de memória. É ligado a todo exercício.
- `src/explicador.cpp`: a explicação de cada erro.
- `src/realce.cpp`: as cores dos exemplos de código da teoria.
- `compile_flags.txt`: diz ao editor (clangd) onde está o `teste.hpp`.
- `logo.svg` e `icone.svg`: a logo, com e sem o nome.

A ordem é a do nome dos arquivos. No cabeçalho de um exercício, o bloco
`// Saída esperada:` é comparado com o que o programa imprime, e o bloco
`// Entrada do programa:` é o que ele recebe como se fosse digitado.

Depois de mudar algo, rode `./cpplings validar`, ou `./cpplings validar 12 13`
para conferir só alguns: ele confere se todo original falha, se toda solução
passa, se todo erro tem explicação e se nenhuma teoria está faltando. O código do
próprio cpplings é recompilado sozinho quando muda.

## Licença

[MIT](LICENSE). Você pode usar, modificar e distribuir à vontade, mantendo o aviso
da licença. O projeto é entregue como está, sem nenhuma garantia, e o autor não
se responsabiliza por problemas causados pelo uso.

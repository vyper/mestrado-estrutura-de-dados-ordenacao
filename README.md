# Trabalho Prático: Benchmarking e Análise Empírica de Algoritmos de Ordenação

Neste trabalho implementei, instrumentei (tempo, comparações e trocas) e
comparei seis algoritmos clássicos de ordenação (**Bubblesort melhorado,
Insertionsort, Selectionsort, Shellsort, Quicksort clássico com pivô no último
elemento e Heapsort**) e executei os três experimentos do enunciado.

## Estrutura

Organizei o repositório assim:

```
src/         código-fonte em C (ordenacao.c/h + main.c com os 3 experimentos)
data/        dados brutos que gerei (CSVs e log do terminal)
tests/       testes unitários que escrevi (framework Unity, vendorizado em unity/)
```

## Como compilar e executar

Requer `gcc` (ou clang) e `make`.

```bash
make programa        # compila (gcc -Wall -Wextra -std=c11 -O2 -o programa src/main.c src/ordenacao.c -lm)
./programa           # roda os 3 problemas e grava os CSVs em data/
./programa 2         # opcional: roda apenas o problema 2 (idem para 1 e 3)
```

Para salvar o log do terminal junto dos dados (como pede o enunciado):

```bash
./programa | tee data/log_execucao.txt
```

> **Nota (recursão do Quicksort):** o enunciado recomenda `ulimit -s unlimited`
> antes de executar, pois o Quicksort com pivô no último elemento degenera em
> recursão de profundidade N no vetor ordenado. No macOS use
> `ulimit -s hard`; com N=5.000 a pilha padrão (8 MB) já é suficiente.

## Como rodar os testes

```bash
make test            # compila e roda todas as suítes (descobertas em tests/ordenacao/test_*.c)
make test-quick      # roda uma suíte específica (bubble, insertion, selection, shell, quick, heap, geradores)
make clean           # remove os binários
```

# philosophers

Implementação do clássico problema do **jantar dos filósofos** de Dijkstra em C, com `pthreads` e `mutexes`. Projeto da **42 Luanda** que exercita programação concorrente, sincronização, e gestão precisa de tempo.

## O que faz

Simula N filósofos sentados em volta de uma mesa circular. Cada filósofo alterna entre três estados: **pensar**, **comer** e **dormir**. Para comer, precisa de pegar dois garfos (um de cada lado) — e há apenas N garfos no total, logo há contenção.

A simulação termina:

- quando um filósofo morre de fome (não comeu dentro do prazo `time_to_die`), **ou**
- quando todos tiverem comido o número mínimo de vezes (se passado como argumento opcional).

Impressões no terminal com timestamp em milissegundos, no formato:

```
[timestamp_ms] [id] has taken a fork
[timestamp_ms] [id] is eating
[timestamp_ms] [id] is sleeping
[timestamp_ms] [id] is thinking
[timestamp_ms] [id] died
```

## Stack

- **Linguagem:** C (C99, `-Wall -Wextra -Werror`)
- **Concorrência:** `pthread_create`, `pthread_join`, `pthread_mutex_*`
- **Timing:** `gettimeofday`, `usleep`

## Estrutura

```
philosopher/
└── philo/
    ├── main.c
    ├── initialization.c    # Setup de filósofos, garfos, mutexes
    ├── threads.c           # Criação e junção de threads
    ├── routine.c           # Ciclo think -> eat -> sleep
    ├── verif_args.c        # Validação de argumentos
    ├── verification.c      # Deteção de morte / condições de paragem
    ├── ft_utils.c
    ├── philo.h
    └── Makefile
```

## Como executar

```bash
cd philo
make

# Uso:
./philo <num_filos> <time_to_die> <time_to_eat> <time_to_sleep> [max_meals]

# Exemplos
./philo 5 800 200 200
./philo 4 410 200 200 7
./philo 1 800 200 200     # caso degenerado - sempre morre
```

### Parâmetros

| Argumento       | Descrição                                        |
| --------------- | ------------------------------------------------ |
| `num_filos`     | Número de filósofos (e de garfos)                |
| `time_to_die`   | ms - desde a última refeição até morrer          |
| `time_to_eat`   | ms - tempo que leva a comer (segura os garfos)   |
| `time_to_sleep` | ms - tempo a dormir depois de comer              |
| `max_meals`     | *opcional* - simulação termina se todos atingem  |

## Regras 42

- Um mutex por garfo, partilhado entre os dois filósofos vizinhos.
- Nenhum filósofo pode morrer sem que a sua morte seja reportada em ≤ 10 ms.
- Sem data races - avaliador usa `valgrind --tool=helgrind`.

## Screenshot

> ![philosophers — logs da simulação no terminal](docs/screenshot.png)

## Autoria

Projeto da **42 Luanda** — @rquilami

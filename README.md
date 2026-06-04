*This project has been created as part of the 42 curriculum by wiaon-in.*

# Philosophers

## Description

Philosophers is the 42 introduction to **concurrent programming**: threads,
mutexes, processes and semaphores. It is a simulation of the classic *dining
philosophers* problem.

> N philosophers sit around a round table with a bowl of spaghetti and N forks
> (one between each pair). A philosopher needs **both** the fork on their left
> and the one on their right to eat. They alternate between **eating**,
> **sleeping** and **thinking**. If a philosopher does not start eating within
> `time_to_die` milliseconds of their last meal, they **die** — and the
> simulation must report it within 10 ms.

The goal is to keep every philosopher alive (no starvation, no deadlock) while
sharing the forks safely (no data races) and reporting state changes without
overlapping log lines.

This repository contains two independent programs:

| Directory      | Program       | Concurrency model                |
| -------------- | ------------- | -------------------------------- |
| `philo/`       | `philo`       | one **thread** per philosopher, one **mutex** per fork |
| `philo_bonus/` | `philo_bonus` | one **process** per philosopher, forks are a **semaphore** |

## Instructions

Both parts need a POSIX system with pthreads. Build with `make`:

```sh
# Mandatory part (threads + mutexes)
cd philo
make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep \
        [number_of_times_each_philosopher_must_eat]

# Bonus part (processes + semaphores)
cd philo_bonus
make
./philo_bonus number_of_philosophers time_to_die time_to_eat time_to_sleep \
              [number_of_times_each_philosopher_must_eat]
```

All times are in **milliseconds**. The optional last argument stops the
simulation once every philosopher has eaten that many times.

Makefile targets (both parts): `all`, `clean`, `fclean`, `re`.

### Usage examples

```sh
./philo 1 800 200 200       # a lone philosopher dies (only one fork)
./philo 5 800 200 200       # five philosophers, nobody should ever die
./philo 4 410 200 200       # tight timing, must still survive
./philo 5 800 200 200 7     # stops cleanly after each has eaten 7 times
./philo 4 310 200 100       # a philosopher starves and dies
```

### Testing

`test_philo.sh` (at the repository root) runs a three-tier harness — build +
norminette + behaviour, boundary/argument edge cases, and memory/stability
(valgrind for leaks, **helgrind for data races**, stress loops):

```sh
bash test_philo.sh
```

## Technical choices

- **Output via `write(2)`, not `printf`.** When stdout is piped it is
  block-buffered, which can delay the "died" message past the 10 ms limit and
  lose lines if the process is killed. A single `write` per fully-built line is
  unbuffered and atomic; a dedicated print mutex/semaphore guarantees lines
  never overlap.
- **Deadlock avoidance** without `time_to_eat`-tuning hacks: even-numbered
  philosophers pick up their forks in the opposite order to odd-numbered ones,
  and even philosophers start with a small delay so the ring never reaches a
  state where everyone holds one fork. The single-philosopher case is handled
  separately (one fork, then wait to die).
- **Death detection** lives in a dedicated monitor (a thread in the mandatory
  part; one monitor thread inside each process in the bonus). `last_meal` and
  `meals_eaten` are protected by a per-philosopher mutex/semaphore, so there are
  no data races.
- **No global variables.** All shared state lives in a `t_data` struct passed by
  pointer.

## Resources

- *The Little Book of Semaphores* — Allen B. Downey (the dining-philosophers
  chapter): https://greenteapress.com/wp/semaphores/
- Linux man pages: `pthread_create(3)`, `pthread_mutex_lock(3)`,
  `pthread_join(3)`, `sem_open(3)`, `sem_wait(3)`, `gettimeofday(2)`,
  `usleep(3)`, `fork(2)`, `waitpid(2)`.
- Dijkstra's original dining-philosophers problem (resource-hierarchy solution).
- **Valgrind / Helgrind** documentation for verifying the "no data races"
  requirement: https://valgrind.org/docs/manual/hg-manual.html

### Use of AI

AI (Claude Code) was used to: scaffold the file/function split so it stays
within the norm, draft the three-tier test harness (`test_philo.sh`), and review
the timing/locking design for data races and deadlocks. Every design decision —
the `write`-based logging, the even/odd fork ordering, the monitor pattern — was
verified by hand against the subject and confirmed with norminette, valgrind and
helgrind before being kept. The implementation is fully understood and can be
explained and modified during defence.

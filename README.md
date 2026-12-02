# Operating Systems Lab Programs (Semester 3)

C programs implementing core operating-system concepts on Linux using POSIX
system calls and threads: process creation, inter-process communication (IPC),
multithreading and synchronization, deadlock handling, and page replacement.

## Programs

| File | Topic | What it shows |
|---|---|---|
| `e3_ipc_shm.c` | IPC: shared memory | Child writes into a System V shared memory segment (`shmget`/`shmat`); parent waits, reads it, then detaches and removes the segment (`shmdt`, `shmctl(IPC_RMID)`). |
| `e4_ipc_pipes.c` | IPC: pipes | Parent sends a message to its child through a `pipe()` created before `fork()`. |
| `e4_zombie.c` | Process lifecycle | Child exits while the parent sleeps without calling `wait()`, leaving a zombie process. |
| `e4_orphan.c` | Process lifecycle | Parent exits first; the still-running child is re-parented as an orphan. |
| `e7_thread.c` | Multithreading | Creates N POSIX threads with `pthread_create()` and joins them. |
| `e8_prod_cons.c` | Synchronization | Producer–consumer with a bounded buffer, counting semaphores (`empty`, `full`) and a mutex. |
| `e8_dining_phil.c` | Synchronization | Dining philosophers with one semaphore per chopstick; deadlock is prevented by resource ordering (always pick up the lower-numbered chopstick first). |
| `e9_deadlock_avoid.c` | Deadlock avoidance | Banker's algorithm: computes the Need matrix and finds a safe sequence, or reports an unsafe state. |
| `e9_deadlock_detect.c` | Deadlock detection | Detection algorithm using the Allocation and Request matrices; lists deadlocked processes. |
| `e10_fifo.c` | Page replacement | First-In-First-Out. |
| `e10_lru.c` | Page replacement | Least Recently Used. |
| `e10_mru.c` | Page replacement | Most Recently Used. |
| `e10_optimal.c` | Page replacement | Optimal (Belady's) algorithm: evicts the page used furthest in the future. |

## Build and run

Requires `gcc` on Linux (or WSL).

```bash
make            # builds every program into bin/ with -Wall -Wextra
./bin/e9_deadlock_avoid
make clean
```

## Sample results

**Banker's algorithm** (5 processes, 3 resource types, the standard textbook example):

```
System is in safe state
Safe sequence is P1 -> P3 -> P4 -> P0 -> P2
```

**Page replacement** on the reference string `7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1` with 3 frames:

| Algorithm | Page faults |
|---|---|
| FIFO | 15 |
| LRU | 12 |
| MRU | 16 |
| Optimal | 9 |

FIFO also reproduces **Belady's anomaly**: the string `1 2 3 4 1 2 5 1 2 3 4 5` gives 9 faults with 3 frames but 10 faults with 4 frames.

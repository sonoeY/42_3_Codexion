*This project has been created as part of the 42 curriculum by soyamagu.*

# Codexion

## Description

Codexion is a project designed to explore shared resource management and safe concurrent programming in a multithreaded environment.

Each coder runs as an independent thread and shares dongles (resources) with neighboring coders.

Each coder repeatedly acquires two dongles, compiles, releases the dongles, debugs, and refactors.

### Table layout (n = 3)

```text
                          🔵 Coder 1
                        /            \
                    　/             　　 \
               🟠 Dongle 3          🟠 Dongle 1
                  /                        \
                 /       .---------.        \
                |      /             \       |
           🔵 Coder 3 |     TABLE     | 🔵 Coder 2
                |      \             /       |
                 \       '---------'        /
                  \                        /
                    \                    /
                      \                /
                         🟠 Dongle 2
```

Coders and dongles alternate around the table. Each coder shares a dongle with each neighboring coder and needs both adjacent dongles to compile.

The simulation ends when either:

- All coders have completed the required number of compilations.
- Any coder burns out.

## Instructions

### Compilation

```bash
make
make clean
make fclean
make re
```

### Execution

```bash
./codexion 3 1000 200 200 200 1 50 fifo
```

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders and dongles |
| `time_to_burnout` | Maximum time allowed since the last compilation started or the simulation began |
| `time_to_compile` | Time required to compile |
| `time_to_debug` | Time required to debug |
| `time_to_refactor` | Time required to refactor |
| `number_of_compiles_required` | Minimum number of compilations required per coder |
| `dongle_cooldown` | Time before a released dongle becomes available again |
| `scheduler` | Resource scheduling policy (`fifo` or `edf`) |

All eight arguments are mandatory. All time values are expressed in milliseconds (ms).

## Blocking cases handled

### Deadlock prevention & Coffman's conditions

The implementation addresses the four necessary conditions for deadlock, known as Coffman's conditions.

| Condition | Definition | Status | Approach |
|---|---|---|---|
| Mutual Exclusion | A resource can be used by only one thread at a time. | Retained | A dongle cannot be used by multiple coders simultaneously. |
| Hold and Wait | A thread holds one or more resources while waiting to acquire additional resources. | Prevented | A coder acquires ownership of both dongles only when both are available. |
| No Preemption | A resource held by a thread cannot be forcibly taken; it must be released by the thread holding it. | Retained | A dongle in use cannot be forcibly taken by another coder. |
| Circular Wait | A set of threads forms a cycle in which each thread waits for a resource held by the next thread. | Prevented | Dongle mutexes are acquired in ascending order of dongle IDs. |

Deadlock prevention is achieved by avoiding hold and wait for dongle ownership and circular wait during dongle mutex acquisition.

### Starvation prevention

A priority queue (heap) is used to manage dongle acquisition requests.

- **FIFO (First In, First Out):** Prioritizes requests in their arrival order.
- **EDF (Earliest Deadline First):** Prioritizes the coder with the earliest burnout deadline.
- **Tie-breaker:** When EDF deadlines are equal, the coder with the smaller ID is prioritized.

```
deadline = last_compile_start + time_to_burnout
```

Additionally, requests from even-numbered coders are intentionally delayed to reduce resource contention and promote concurrent execution.

### Cooldown handling

Each dongle stores its next available time in `ready_at`.

```
ready_at = release_time + dongle_cooldown
```

A dongle cannot be acquired again until the current time reaches `ready_at`.

### Precise burnout detection

A dedicated monitor thread checks the time elapsed since each coder's last compilation started.

```
elapsed_time = current_time - last_compile_start
```

When the elapsed time reaches or exceeds `time_to_burnout`, the monitor prints a burnout message and updates the stop flag.

The burnout message must be printed within 10 ms of the actual burnout time, as required by the project.

Each coder checks the stop flag before starting an action and between short `usleep()` intervals, allowing the thread to terminate promptly when the simulation stops.

### Log serialization

All log output is protected by a shared mutex (`mtx_log`).

This ensures that only one thread can print a log message at a time, preventing messages from interleaving.

## Thread synchronization mechanisms

### Synchronization primitives

The implementation uses `pthread_mutex_t` to synchronize access to shared resources.

| Mutex | Protected resource |
|---|---|
| `mtx_stop` | Simulation stop flag, Compilation counts and last compilation start time updates |
| `mtx_log` | Log output |
| `mtx_dgl` | Shared dongle state |

### Shared resource management & race condition prevention

Shared mutable data is generally protected by mutexes. The start state is set under `mtx_stop`; after a thread observes that the state is no longer `WAITING`, the state is not changed again.

For example, the process of checking dongle availability and updating its ownership is protected by mutexes within a single critical section.

This prevents multiple coders from acquiring the same dongle simultaneously.

### Thread-safe communication

Coder and monitor threads communicate through shared variables.

| Shared data | Mutex | Purpose |
|---|---|---|
| `is_stop` | `mtx_stop` | Shares the simulation's termination status |
| `compile_count` | `mtx_stop` | Shares each coder's compilation count |
| `last_compile_start` | `mtx_stop` | Shares the compilation start time required for burnout detection |
| `state` | `mtx_stop` during publication and waiting | Coordinates the start or cancellation of the simulation |

For example, the monitor updates `is_stop`, while coders read it to determine whether they should terminate.

Both operations are protected by `mtx_stop` to prevent data races and ensure thread-safe communication.

## Resources

### References

- [Deadlock and Coffman's conditions](https://qiita.com/gts/items/11a113cbb3eef893d9fe)
- [Concurrency vs. Parallelism](http://blog.framinal.life/entry/2020/04/05/204055)
- [gettimeofday](https://man7.org/linux/man-pages/man2/gettimeofday.2.html)
- [pthread_mutex_init / pthread_mutex_destroy](https://pubs.opengroup.org/onlinepubs/9799919799/functions/pthread_mutex_destroy.html)
- Linux manual pages

### AI Usage

- **Design:** Creating flowcharts, breaking down implementation tasks, and exploring data structure designs.
- **Technical understanding:** Learning about enums, POSIX threads, and heap structures.
- **Debugging:** Investigating runtime errors, Norminette errors, uninitialized variables, and unexpected output.
- **Validation:** Analyzing potential data races and reviewing compliance with project requirements.
- **Documentation:** Organizing the README, reviewing technical explanations, and translating the documentation into English.

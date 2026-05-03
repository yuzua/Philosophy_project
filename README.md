*This project has been created as part of the 42 curriculum by skeita.*

## Description

This project is an implementation of the Dining Philosophers problem.

Several philosophers sit around a round table and repeatedly alternate between
eating, sleeping, and thinking. To eat, a philosopher must hold two forks. Each
fork is represented by a mutex, and each philosopher runs in its own thread.

The project focuses on thread synchronization, shared state protection, death
detection, output serialization, and resource cleanup. The current
implementation uses a waiter-style control layer to decide when a philosopher
may try to take forks. This helps avoid deadlocks and reduces starvation by
prioritizing philosophers whose last meal was the longest time ago.

## Instructions

Compile the mandatory program from the `philo/` directory:

```sh
cd philo
make
```

Run it with:

```sh
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

Arguments:

- `number_of_philosophers`: number of philosophers. The number of forks is the same.
- `time_to_die`: time in milliseconds before a philosopher dies if they do not start eating.
- `time_to_eat`: time in milliseconds spent eating.
- `time_to_sleep`: time in milliseconds spent sleeping.
- `number_of_times_each_philosopher_must_eat`: optional limit. If provided, the simulation stops after every philosopher has eaten at least this many times.

Examples:

```sh
./philo 1 800 200 200
./philo 5 800 200 200
./philo 5 800 200 200 7
./philo 4 410 200 200
./philo 4 310 200 100
```

## Technical Choices

### Terms Learned in This Project

- `thread`: A unit of execution that runs concurrently inside one process. In this project, each philosopher is represented by one thread.
- `mutex`: A lock used to prevent simultaneous access to shared data or shared resources. This project uses mutexes to protect forks, output, the stop flag, and meal timestamps.
- `race condition`: A situation where multiple threads read or write the same data at the same time, causing the result to depend on execution timing.
- `deadlock`: A situation where multiple threads wait forever for locks held by each other, so the program can no longer make progress.
- `starvation`: A situation where the program is not deadlocked, but one specific thread cannot obtain the resources it needs for too long.
- `livelock`: A situation where threads are still running, but they keep reacting to each other in a way that prevents real progress.
- `monitor thread`: A separate thread that checks whether a philosopher has died or whether all philosophers have eaten enough times.
- `critical section`: A section of code that must not be executed by multiple threads at the same time. It is protected by a mutex.
- `resource hierarchy`: A strategy that assigns an order to resources and always locks them in that order to avoid circular waiting. This was considered during the project, but the final implementation uses a waiter-style control layer.
- `odd/even fork ordering`: A strategy where philosophers pick up forks in a different order depending on whether their id is odd or even. This was considered to reduce neighboring philosophers competing in the same order.
- `waiter`: A mediator that decides whether a philosopher may try to take forks. In this implementation, `enter_waiter()` plays that role.
- `semaphore`: A synchronization mechanism that manages available resources as a count. The mandatory part uses `pthread_mutex_t`, not semaphores, but semaphores are related to the waiter and N-1 limit ideas.

### Minimal Thread Example in C

`pthread_create` creates a thread, and `pthread_join` waits for it to finish.

```c
#include <pthread.h>
#include <stdio.h>

void	*routine(void *arg)
{
	int	id;

	id = *(int *)arg;
	printf("thread %d is running\n", id);
	return (NULL);
}

int	main(void)
{
	pthread_t	thread;
	int			id;

	id = 1;
	pthread_create(&thread, NULL, routine, &id);
	pthread_join(thread, NULL);
	return (0);
}
```

### Minimal Mutex Example in C

When multiple threads update the same variable, the critical section should be
protected with `pthread_mutex_lock` and `pthread_mutex_unlock`.

```c
#include <pthread.h>

int				count = 0;
pthread_mutex_t	mutex;

void	*routine(void *arg)
{
	(void)arg;
	pthread_mutex_lock(&mutex);
	count++;
	pthread_mutex_unlock(&mutex);
	return (NULL);
}

int	main(void)
{
	pthread_t	t1;
	pthread_t	t2;

	pthread_mutex_init(&mutex, NULL);
	pthread_create(&t1, NULL, routine, NULL);
	pthread_create(&t2, NULL, routine, NULL);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_mutex_destroy(&mutex);
	return (0);
}
```

### Overall Flow

```mermaid
sequenceDiagram
    participant Main
    participant Philosopher
    participant Waiter
    participant Monitor

    Main->>Main: validate_args()
    Main->>Main: init_table(), init_forks(), init_philos()
    Main->>Philosopher: pthread_create() for each philosopher
    Main->>Monitor: pthread_create() for monitor

    loop while stop_flag is false
        Philosopher->>Waiter: enter_waiter()
        Waiter-->>Philosopher: permission if both forks are available
        Philosopher->>Philosopher: lock forks
        Philosopher->>Philosopher: update last_meal_ms and meals_eaten
        Philosopher->>Philosopher: eat, unlock forks
        Philosopher->>Waiter: leave_waiter()
        Philosopher->>Philosopher: sleep and think
        Monitor->>Monitor: check_death()
        Monitor->>Monitor: all_philos_satisfied()
    end

    Main->>Main: join_threads()
    Main->>Main: cleanup_table()
```

### How the Main Problems Are Handled

#### Deadlock

Deadlock can happen if every philosopher holds one fork and waits forever for
the other fork.

In this implementation, a philosopher must pass through `enter_waiter()` before
trying to lock fork mutexes. `enter_waiter()` is protected by `waiter_mutex` and
checks:

- `available_seats` is greater than zero.
- Both `first_fork` and `second_fork` are available.
- The philosopher has priority compared with other philosophers who can also enter.

Relevant parts:

- `enter_waiter()`
- `leave_waiter()`
- `t_table.waiter_mutex`
- `t_table.fork_available`
- `t_table.available_seats`

#### Race Conditions

Race conditions can occur when multiple threads access shared values such as
`stop_flag`, `last_meal_ms`, `meals_eaten`, or output at the same time.

This implementation protects each shared state with mutexes:

- `stop_flag` is protected by `stop_mutex` and accessed through `get_stop_flag()` and `set_stop_flag()`.
- `last_meal_ms` and `meals_eaten` are protected by each philosopher's `meal_mutex`.
- Output is protected by `print_mutex` to avoid mixed logs.
- Waiter decisions are protected by `waiter_mutex` so fork availability is handled consistently.

Relevant parts:

- `get_stop_flag()`
- `set_stop_flag()`
- `print_status()`
- `print_death()`
- `eat()`
- `read_last_meal()`
- `enter_waiter()`
- `leave_waiter()`

#### Starvation

Starvation can happen when the program is not deadlocked, but a specific
philosopher cannot eat for too long.

When the waiter decides who may eat, it compares `last_meal_ms` values and
prioritizes the philosopher who has waited longer since their last meal. This
prevents a philosopher who has just eaten from repeatedly getting priority.

Relevant parts:

- `has_waiter_priority()`
- `read_last_meal()`
- `enter_waiter()`

#### Death Detection

The monitor thread periodically checks every philosopher's `last_meal_ms`.
If the difference between the current time and `last_meal_ms` is greater than or
equal to `time_to_die`, that philosopher is considered dead.

When a death is detected, `stop_flag` is set so normal logs stop being printed.
The death message is printed by `print_death()`.

Relevant parts:

- `monitor_routine()`
- `check_death()`
- `print_death()`
- `set_stop_flag()`

#### Ending by Meal Count

If the optional argument `number_of_times_each_philosopher_must_eat` is
provided, the simulation ends when every philosopher has eaten at least that
many times.

Relevant parts:

- `all_philos_satisfied()`
- `monitor_routine()`

## Resources

- Dining Philosophers problem: https://en.wikipedia.org/wiki/Dining_philosophers_problem
- POSIX threads overview: https://man7.org/linux/man-pages/man7/pthreads.7.html
- `pthread_create`: https://man7.org/linux/man-pages/man3/pthread_create.3.html
- `pthread_mutex_lock`: https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html
- `gettimeofday`: https://man7.org/linux/man-pages/man2/gettimeofday.2.html
- `usleep`: https://man7.org/linux/man-pages/man3/usleep.3.html

AI assistance was used during this project for:

- Comparing synchronization strategies such as resource hierarchy, odd/even fork
  ordering, and waiter-style control.
- Reviewing code structure and helping identify race conditions, starvation
  risks, and log ordering issues.
- Suggesting test cases for typical, boundary, and invalid input scenarios.
- Drafting this README according to the required project format.

All implementation decisions and final code changes were reviewed and tested by
the project author.

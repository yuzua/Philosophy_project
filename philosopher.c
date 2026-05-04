#include <limits.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

typedef struct s_table	t_table;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_meal_ms;
	int				left_fork;
	int				right_fork;
	int				first_fork;
	int				second_fork;
	pthread_mutex_t	meal_mutex;
	t_table			*table;
}	t_philo;

typedef struct s_table
{
	int				number_of_philosophers;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	long long		start_time_ms;
	bool			stop_flag;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	waiter_mutex;
	pthread_mutex_t	*forks;
	bool			*fork_available;
	t_philo			*philos;
	pthread_t		*philo_threads;
	pthread_t		monitor_thread;
	int				available_seats;
	int				forks_initialized;
	int				philos_initialized;
	int				threads_started;
	bool			stop_mutex_initialized;
	bool			print_mutex_initialized;
	bool			waiter_mutex_initialized;
	bool			monitor_started;
}	t_table;

static bool			validate_args(int argc, char *argv[]);
static bool			init_simulation(t_table *table, int argc, char *argv[]);
static int			parse_positive_int(char *value);
static bool			is_digits_only(char *value);
long int			ft_atoi(char *v);
static bool			init_table(t_table *table, int argc, char *argv[]);
static void			set_table_args(t_table *table, int argc, char *argv[]);
static bool			init_table_state(t_table *table);
static bool			init_table_mutexes(t_table *table);
static bool			init_forks(t_table *table);
static bool			init_philos(t_table *table);
static bool			init_philo(t_philo *philo, t_table *table, int i);
static long long	get_time_ms(void);
static void			smart_sleep_ms(long long duration_ms, t_table *table);
static bool			get_stop_flag(t_table *table);
static void			set_stop_flag(t_table *table, bool value);
static void			print_status(t_philo *philo, const char *status);
static bool			start_threads(t_table *table);
static void			join_threads(t_table *table);
static void			cleanup_table(t_table *table);
static void			print_death(t_table *table, t_philo *philo,
						long long current_ms);
static void			*philo_routine(void *arg);
static void			wait_initial_turn(t_philo *philo, t_table *table);
static void			handle_single_philo(t_philo *philo, t_table *table);
static void			eat(t_philo *philo, t_table *table);
static bool			enter_waiter(t_philo *philo, t_table *table);
static bool			has_waiter_priority(t_philo *philo, t_table *table);
static long long	read_last_meal(t_philo *philo);
static void			leave_waiter(t_philo *philo, t_table *table);
static void			*monitor_routine(void *arg);
static bool			check_death(t_table *table);
static bool			all_philos_satisfied(t_table *table);

int	main(int argc, char *argv[])
{
	t_table	table;

	if (!validate_args(argc, argv))
		return (EXIT_FAILURE);
	if (!init_simulation(&table, argc, argv))
		return (EXIT_FAILURE);
	if (!start_threads(&table))
	{
		set_stop_flag(&table, true);
		join_threads(&table);
		cleanup_table(&table);
		return (EXIT_FAILURE);
	}
	join_threads(&table);
	cleanup_table(&table);
	return (EXIT_SUCCESS);
}

static bool	init_simulation(t_table *table, int argc, char *argv[])
{
	if (!init_table(table, argc, argv))
		return (false);
	if (!init_forks(table))
	{
		cleanup_table(table);
		return (false);
	}
	if (!init_philos(table))
	{
		cleanup_table(table);
		return (false);
	}
	return (true);
}

static bool	validate_args(int argc, char *argv[])
{
	int	i;
	if (argc < 5 || 6 < argc)
	{
		printf("引数が足りない もしくは 多すぎます");
		return (false);
	}
	i = 1;
	while (i < argc)
	{
		if (parse_positive_int(argv[i]) == -1)
		{
			printf("引数の値が大きすぎる もしくは 小さすぎます");
			return (false);
		}
		i++;
	}
	return (true);
}

static int	parse_positive_int(char *value)
{
	long int	v;

	if (!is_digits_only(value))
		return (-1);
	v = ft_atoi(value);
	if (v <= 0 || INT_MAX < v)
		return (-1);
	return (v);
}

static bool	is_digits_only(char *value)
{
	int	i;

	if (!value || value[0] == '\0')
		return (false);
	i = 0;
	while (value[i])
	{
		if (value[i] < '0' || '9' < value[i])
			return (false);
		i++;
	}
	return (true);
}

long int	ft_atoi(char *v)
{
	int i;
	int sign;
	long int	result;

	i = 0;
	while (v[i] == ' ' || ('\t' <= v[i] && v[i] <= '\r'))
		i++;
	sign = 1;
	if (v[i] == '+' || v[i] == '-')
	{
		if (v[i] == '-')
			sign = -1;
		i++;
	}
	result = 0;
	while ('0' <= v[i] && v[i] <= '9')
	{
		if (result > LONG_MAX / 10
			|| (result == LONG_MAX / 10 && (long)v[i] - '0' > (LONG_MAX % 10)))
			return (-1);
		result = (result * 10) + (v[i] - '0');
		i++;
	}
	return (result * sign);
}

static bool	init_table(t_table *table, int argc, char *argv[])
{
	set_table_args(table, argc, argv);
	if (!init_table_state(table))
		return (false);
	return (init_table_mutexes(table));
}

static void	set_table_args(t_table *table, int argc, char *argv[])
{
	table->number_of_philosophers = parse_positive_int(argv[1]);
	table->time_to_die = parse_positive_int(argv[2]);
	table->time_to_eat = parse_positive_int(argv[3]);
	table->time_to_sleep = parse_positive_int(argv[4]);
	if (argc == 6)
		table->must_eat = parse_positive_int(argv[5]);
	else
		table->must_eat = -1;
}

static bool	init_table_state(t_table *table)
{
	table->start_time_ms = get_time_ms();
	if (table->start_time_ms == -1)
		return (false);
	table->stop_flag = false;
	table->forks = NULL;
	table->fork_available = NULL;
	table->philos = NULL;
	table->philo_threads = NULL;
	table->available_seats = table->number_of_philosophers - 1;
	table->forks_initialized = 0;
	table->philos_initialized = 0;
	table->threads_started = 0;
	table->stop_mutex_initialized = false;
	table->print_mutex_initialized = false;
	table->waiter_mutex_initialized = false;
	table->monitor_started = false;
	return (true);
}

static bool	init_table_mutexes(t_table *table)
{
	if (pthread_mutex_init(&table->stop_mutex, NULL) != 0)
		return (false);
	table->stop_mutex_initialized = true;
	if (pthread_mutex_init(&table->print_mutex, NULL) != 0)
		return (false);
	table->print_mutex_initialized = true;
	if (pthread_mutex_init(&table->waiter_mutex, NULL) != 0)
		return (false);
	table->waiter_mutex_initialized = true;
	return (true);
}

static bool	init_forks(t_table *table)
{
	int	i;

	table->forks = malloc(sizeof(pthread_mutex_t) * table->number_of_philosophers);
	if (!table->forks)
		return (false);
	table->fork_available = malloc(sizeof(bool)
			* table->number_of_philosophers);
	if (!table->fork_available)
		return (false);
	i = 0;
	while (i < table->number_of_philosophers)
	{
		table->fork_available[i] = true;
		if (pthread_mutex_init(&table->forks[i], NULL) != 0)
			return (false);
		table->forks_initialized++;
		i++;
	}
	return (true);
}

static bool	init_philos(t_table *table)
{
	int	i;

	table->philos = malloc(sizeof(t_philo) * table->number_of_philosophers);
	if (!table->philos)
		return (false);
	table->philo_threads = malloc(sizeof(pthread_t) * table->number_of_philosophers);
	if (!table->philo_threads)
		return (false);
	i = 0;
	while (i < table->number_of_philosophers)
	{
		if (!init_philo(&table->philos[i], table, i))
			return (false);
		i++;
	}
	return (true);
}

static bool	init_philo(t_philo *philo, t_table *table, int i)
{
	philo->id = i + 1;
	philo->meals_eaten = 0;
	philo->last_meal_ms = table->start_time_ms;
	philo->table = table;
	philo->left_fork = i;
	philo->right_fork = (i + 1) % table->number_of_philosophers;
	if (philo->id % 2 == 0)
	{
		philo->first_fork = philo->left_fork;
		philo->second_fork = philo->right_fork;
	}
	else
	{
		philo->first_fork = philo->right_fork;
		philo->second_fork = philo->left_fork;
	}
	if (pthread_mutex_init(&philo->meal_mutex, NULL) != 0)
		return (false);
	table->philos_initialized++;
	return (true);
}

static long long	get_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		return (-1);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000LL));
}

static void	smart_sleep_ms(long long duration_ms, t_table *table)
{
	long long	start;
	long long	now;

	start = get_time_ms();
	if (start == -1)
		return ;
	while (!get_stop_flag(table))
	{
		now = get_time_ms();
		if (now == -1 || now - start >= duration_ms)
			break ;
		usleep(500);
	}
}

static bool	get_stop_flag(t_table *table)
{
	bool	value;

	pthread_mutex_lock(&table->stop_mutex);
	value = table->stop_flag;
	pthread_mutex_unlock(&table->stop_mutex);
	return (value);
}

static void	set_stop_flag(t_table *table, bool value)
{
	pthread_mutex_lock(&table->stop_mutex);
	table->stop_flag = value;
	pthread_mutex_unlock(&table->stop_mutex);
}

static void	print_status(t_philo *philo, const char *status)
{
	long long	elapsed_time;

	pthread_mutex_lock(&philo->table->print_mutex);
	elapsed_time = get_time_ms() - philo->table->start_time_ms;
	pthread_mutex_lock(&philo->table->stop_mutex);
	if (!philo->table->stop_flag)
		printf("%lld %d %s\n", elapsed_time, philo->id, status);
	pthread_mutex_unlock(&philo->table->stop_mutex);
	pthread_mutex_unlock(&philo->table->print_mutex);
}

static bool	start_threads(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->number_of_philosophers)
	{
		if (pthread_create(&table->philo_threads[i], NULL,
				philo_routine, &table->philos[i]) != 0)
			return (false);
		table->threads_started++;
		i++;
	}
	if (pthread_create(&table->monitor_thread, NULL,
			monitor_routine, table) != 0)
		return (false);
	table->monitor_started = true;
	return (true);
}

static void	join_threads(t_table *table)
{
	int	i;

	if (table->monitor_started)
		if (pthread_join(table->monitor_thread, NULL) != 0)
			return ;
	i = 0;
	while (i < table->threads_started)
	{
		if (pthread_join(table->philo_threads[i], NULL) != 0)
			return ;
		i++;
	}
}

static void	cleanup_table(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->philos_initialized)
		pthread_mutex_destroy(&table->philos[i++].meal_mutex);
	i = 0;
	while (i < table->forks_initialized)
		pthread_mutex_destroy(&table->forks[i++]);
	if (table->stop_mutex_initialized)
		pthread_mutex_destroy(&table->stop_mutex);
	if (table->print_mutex_initialized)
		pthread_mutex_destroy(&table->print_mutex);
	if (table->waiter_mutex_initialized)
		pthread_mutex_destroy(&table->waiter_mutex);
	free(table->forks);
	free(table->fork_available);
	free(table->philos);
	free(table->philo_threads);
}

static void	print_death(t_table *table, t_philo *philo, long long current_ms)
{
	pthread_mutex_lock(&table->print_mutex);
	printf("%lld %d died\n", current_ms - table->start_time_ms, philo->id);
	pthread_mutex_unlock(&table->print_mutex);
}

static void	*philo_routine(void *arg)
{
	t_philo	*philo;
	t_table	*table;

	philo = (t_philo *)arg;
	table = philo->table;
	if (table->number_of_philosophers == 1)
	{
		handle_single_philo(philo, table);
		return (NULL);
	}
	wait_initial_turn(philo, table);
	while (!get_stop_flag(table))
	{
		eat(philo, table);
		print_status(philo, "is sleeping");
		smart_sleep_ms(table->time_to_sleep, table);
		print_status(philo, "is thinking");
	}
	return (NULL);
}

static void	wait_initial_turn(t_philo *philo, t_table *table)
{
	int	step;
	int	slot;

	if (table->number_of_philosophers % 2 == 0)
	{
		if (philo->id % 2 == 0)
			smart_sleep_ms(table->time_to_eat / 2, table);
		return ;
	}
	step = (table->number_of_philosophers + 1) / 2;
	slot = ((philo->id - 1) * step) % table->number_of_philosophers;
	smart_sleep_ms(slot * (table->time_to_eat / 2), table);
}

static void	handle_single_philo(t_philo *philo, t_table *table)
{
	pthread_mutex_lock(&table->forks[philo->first_fork]);
	print_status(philo, "has taken a fork");
	smart_sleep_ms(table->time_to_die, table);
	pthread_mutex_unlock(&table->forks[philo->first_fork]);
}

static void	eat(t_philo	*philo, t_table	*table)
{
	if (!enter_waiter(philo, table))
		return ;
	pthread_mutex_lock(&table->forks[philo->first_fork]);
	print_status(philo, "has taken a fork");
	pthread_mutex_lock(&table->forks[philo->second_fork]);
	print_status(philo, "has taken a fork");
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal_ms = get_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_mutex);
	print_status(philo, "is eating");
	smart_sleep_ms(table->time_to_eat, table);
	pthread_mutex_unlock(&table->forks[philo->second_fork]);
	pthread_mutex_unlock(&table->forks[philo->first_fork]);
	leave_waiter(philo, table);
}

static bool	enter_waiter(t_philo *philo, t_table *table)
{
	while (!get_stop_flag(table))
	{
		pthread_mutex_lock(&table->waiter_mutex);
		if (table->available_seats > 0
			&& table->fork_available[philo->first_fork]
			&& table->fork_available[philo->second_fork]
			&& has_waiter_priority(philo, table))
		{
			table->available_seats--;
			table->fork_available[philo->first_fork] = false;
			table->fork_available[philo->second_fork] = false;
			pthread_mutex_unlock(&table->waiter_mutex);
			return (true);
		}
		pthread_mutex_unlock(&table->waiter_mutex);
		usleep(100);
	}
	return (false);
}

static bool	has_waiter_priority(t_philo *philo, t_table *table)
{
	int			i;
	long long	my_last_meal;
	long long	other_last_meal;
	t_philo		*other;

	i = 0;
	my_last_meal = read_last_meal(philo);
	while (i < table->number_of_philosophers)
	{
		other = &table->philos[i];
		if (other != philo && table->fork_available[other->first_fork]
			&& table->fork_available[other->second_fork])
		{
			other_last_meal = read_last_meal(other);
			if (other_last_meal < my_last_meal)
				return (false);
		}
		i++;
	}
	return (true);
}

static long long	read_last_meal(t_philo *philo)
{
	long long	last_meal_ms;

	pthread_mutex_lock(&philo->meal_mutex);
	last_meal_ms = philo->last_meal_ms;
	pthread_mutex_unlock(&philo->meal_mutex);
	return (last_meal_ms);
}

static void	leave_waiter(t_philo *philo, t_table *table)
{
	pthread_mutex_lock(&table->waiter_mutex);
	table->fork_available[philo->first_fork] = true;
	table->fork_available[philo->second_fork] = true;
	table->available_seats++;
	pthread_mutex_unlock(&table->waiter_mutex);
}

static void	*monitor_routine(void *arg)
{
	t_table	*table;

	table = (t_table *)arg;
	while (!get_stop_flag(table))
	{
		if (check_death(table))
			break ;
		if (all_philos_satisfied(table))
		{
			set_stop_flag(table, true);
			break ;
		}
		usleep(1000);
	}
	return (NULL);
}

static bool	check_death(t_table *table)
{
	int	i;
	long long	current_ms;
	long long	last_meal_ms;

	i = 0;
	while (i < table->number_of_philosophers)
	{
		pthread_mutex_lock(&table->philos[i].meal_mutex);
		last_meal_ms = table->philos[i].last_meal_ms;
		pthread_mutex_unlock(&table->philos[i].meal_mutex);
		current_ms = get_time_ms();
		if (current_ms - last_meal_ms >= table->time_to_die)
		{
			print_death(table, &table->philos[i], current_ms);
			set_stop_flag(table, true);
			return (true);
		}
		i++;
	}
	return (false);
}

static bool	all_philos_satisfied(t_table *table)
{
	int	i;
	int	meals_eaten;

	if (table->must_eat == -1)
		return (false);
	i = 0;
	while (i < table->number_of_philosophers)
	{
		pthread_mutex_lock(&table->philos[i].meal_mutex);
		meals_eaten = table->philos[i].meals_eaten;
		pthread_mutex_unlock(&table->philos[i].meal_mutex);
		if (meals_eaten < table->must_eat)
			return (false);
		i++;
	}
	return (true);
}

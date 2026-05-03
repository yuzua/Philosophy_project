/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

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

bool		validate_args(int argc, char *argv[]);
int			parse_arg(char *value);
bool		init_simulation(t_table *table, int argc, char *argv[]);
bool		init_table(t_table *table, int argc, char *argv[]);
bool		init_forks(t_table *table);
bool		init_philos(t_table *table);
bool		start_threads(t_table *table);
void		join_threads(t_table *table);
void		cleanup_table(t_table *table);
long long	get_time_ms(void);
void		smart_sleep_ms(long long duration_ms, t_table *table);
bool		get_stop_flag(t_table *table);
void		set_stop_flag(t_table *table, bool value);
void		print_status(t_philo *philo, const char *status);
void		print_death(t_table *table, t_philo *philo, long long current_ms);
long long	read_last_meal(t_philo *philo);
int			read_meals_eaten(t_philo *philo);
bool		enter_waiter(t_philo *philo, t_table *table);
void		leave_waiter(t_philo *philo, t_table *table);
void		eat(t_philo *philo, t_table *table);
void		*philo_routine(void *arg);
void		*monitor_routine(void *arg);

#endif

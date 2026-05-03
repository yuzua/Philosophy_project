/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_table.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	set_table_args(t_table *table, int argc, char *argv[])
{
	table->number_of_philosophers = parse_arg(argv[1]);
	table->time_to_die = parse_arg(argv[2]);
	table->time_to_eat = parse_arg(argv[3]);
	table->time_to_sleep = parse_arg(argv[4]);
	if (argc == 6)
		table->must_eat = parse_arg(argv[5]);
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

bool	init_table(t_table *table, int argc, char *argv[])
{
	set_table_args(table, argc, argv);
	if (!init_table_state(table))
		return (false);
	return (init_table_mutexes(table));
}

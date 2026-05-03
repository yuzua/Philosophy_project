/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

bool	start_threads(t_table *table)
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

void	join_threads(t_table *table)
{
	int	i;

	if (table->monitor_started)
	{
		if (pthread_join(table->monitor_thread, NULL) != 0)
			return ;
	}
	i = 0;
	while (i < table->threads_started)
	{
		if (pthread_join(table->philo_threads[i], NULL) != 0)
			return ;
		i++;
	}
}

void	cleanup_table(t_table *table)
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

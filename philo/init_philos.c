/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_philos.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	set_fork_order(t_philo *philo)
{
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
}

static bool	init_philo(t_philo *philo, t_table *table, int i)
{
	philo->id = i + 1;
	philo->meals_eaten = 0;
	philo->last_meal_ms = table->start_time_ms;
	philo->table = table;
	philo->left_fork = i;
	philo->right_fork = (i + 1) % table->number_of_philosophers;
	set_fork_order(philo);
	if (pthread_mutex_init(&philo->meal_mutex, NULL) != 0)
		return (false);
	table->philos_initialized++;
	return (true);
}

bool	init_philos(t_table *table)
{
	int	i;

	table->philos = malloc(sizeof(t_philo) * table->number_of_philosophers);
	if (!table->philos)
		return (false);
	table->philo_threads = malloc(sizeof(pthread_t)
			* table->number_of_philosophers);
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

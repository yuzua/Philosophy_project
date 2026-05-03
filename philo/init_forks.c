/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_forks.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

bool	init_forks(t_table *table)
{
	int	i;

	table->forks = malloc(sizeof(pthread_mutex_t)
			* table->number_of_philosophers);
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

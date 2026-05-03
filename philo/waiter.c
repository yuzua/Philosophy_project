/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   waiter.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	can_enter(t_philo *philo, t_table *table)
{
	if (table->available_seats <= 0)
		return (false);
	if (!table->fork_available[philo->first_fork])
		return (false);
	if (!table->fork_available[philo->second_fork])
		return (false);
	return (true);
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
		if (other != philo && can_enter(other, table))
		{
			other_last_meal = read_last_meal(other);
			if (other_last_meal < my_last_meal)
				return (false);
		}
		i++;
	}
	return (true);
}

bool	enter_waiter(t_philo *philo, t_table *table)
{
	while (!get_stop_flag(table))
	{
		pthread_mutex_lock(&table->waiter_mutex);
		if (can_enter(philo, table) && has_waiter_priority(philo, table))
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

void	leave_waiter(t_philo *philo, t_table *table)
{
	pthread_mutex_lock(&table->waiter_mutex);
	table->fork_available[philo->first_fork] = true;
	table->fork_available[philo->second_fork] = true;
	table->available_seats++;
	pthread_mutex_unlock(&table->waiter_mutex);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	is_philo_dead(t_table *table, int i)
{
	long long	current_ms;
	long long	last_meal_ms;

	last_meal_ms = read_last_meal(&table->philos[i]);
	current_ms = get_time_ms();
	if (current_ms - last_meal_ms >= table->time_to_die)
	{
		set_stop_flag(table, true);
		print_death(table, &table->philos[i], current_ms);
		return (true);
	}
	return (false);
}

static bool	check_death(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->number_of_philosophers)
	{
		if (is_philo_dead(table, i))
			return (true);
		i++;
	}
	return (false);
}

static bool	all_philos_satisfied(t_table *table)
{
	int	i;

	if (table->must_eat == -1)
		return (false);
	i = 0;
	while (i < table->number_of_philosophers)
	{
		if (read_meals_eaten(&table->philos[i]) < table->must_eat)
			return (false);
		i++;
	}
	return (true);
}

void	*monitor_routine(void *arg)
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

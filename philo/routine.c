/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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

void	*philo_routine(void *arg)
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

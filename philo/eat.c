/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	start_eating(t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal_ms = get_time_ms();
	pthread_mutex_unlock(&philo->meal_mutex);
	print_status(philo, "is eating");
}

static void	finish_eating(t_philo *philo)
{
	pthread_mutex_lock(&philo->meal_mutex);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_mutex);
}

void	eat(t_philo *philo, t_table *table)
{
	if (!enter_waiter(philo, table))
		return ;
	pthread_mutex_lock(&table->forks[philo->first_fork]);
	print_status(philo, "has taken a fork");
	pthread_mutex_lock(&table->forks[philo->second_fork]);
	print_status(philo, "has taken a fork");
	start_eating(philo);
	smart_sleep_ms(table->time_to_eat, table);
	finish_eating(philo);
	pthread_mutex_unlock(&table->forks[philo->second_fork]);
	pthread_mutex_unlock(&table->forks[philo->first_fork]);
	leave_waiter(philo, table);
}

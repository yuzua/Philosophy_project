/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_status(t_philo *philo, const char *status)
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

void	print_death(t_table *table, t_philo *philo, long long current_ms)
{
	pthread_mutex_lock(&table->print_mutex);
	printf("%lld %d died\n", current_ms - table->start_time_ms, philo->id);
	pthread_mutex_unlock(&table->print_mutex);
}

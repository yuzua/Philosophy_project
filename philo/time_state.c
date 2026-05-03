/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		return (-1);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000LL));
}

void	smart_sleep_ms(long long duration_ms, t_table *table)
{
	long long	start;
	long long	now;

	start = get_time_ms();
	if (start == -1)
		return ;
	while (!get_stop_flag(table))
	{
		now = get_time_ms();
		if (now == -1 || now - start >= duration_ms)
			break ;
		usleep(500);
	}
}

bool	get_stop_flag(t_table *table)
{
	bool	value;

	pthread_mutex_lock(&table->stop_mutex);
	value = table->stop_flag;
	pthread_mutex_unlock(&table->stop_mutex);
	return (value);
}

void	set_stop_flag(t_table *table, bool value)
{
	pthread_mutex_lock(&table->stop_mutex);
	table->stop_flag = value;
	pthread_mutex_unlock(&table->stop_mutex);
}

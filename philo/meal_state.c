/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meal_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	read_last_meal(t_philo *philo)
{
	long long	last_meal_ms;

	pthread_mutex_lock(&philo->meal_mutex);
	last_meal_ms = philo->last_meal_ms;
	pthread_mutex_unlock(&philo->meal_mutex);
	return (last_meal_ms);
}

int	read_meals_eaten(t_philo *philo)
{
	int	meals_eaten;

	pthread_mutex_lock(&philo->meal_mutex);
	meals_eaten = philo->meals_eaten;
	pthread_mutex_unlock(&philo->meal_mutex);
	return (meals_eaten);
}

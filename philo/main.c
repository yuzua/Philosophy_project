/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char *argv[])
{
	t_table	table;

	if (!validate_args(argc, argv))
		return (EXIT_FAILURE);
	if (!init_simulation(&table, argc, argv))
		return (EXIT_FAILURE);
	if (!start_threads(&table))
	{
		set_stop_flag(&table, true);
		join_threads(&table);
		cleanup_table(&table);
		return (EXIT_FAILURE);
	}
	join_threads(&table);
	cleanup_table(&table);
	return (EXIT_SUCCESS);
}

bool	init_simulation(t_table *table, int argc, char *argv[])
{
	if (!init_table(table, argc, argv))
	{
		cleanup_table(table);
		return (false);
	}
	if (!init_forks(table))
	{
		cleanup_table(table);
		return (false);
	}
	if (!init_philos(table))
	{
		cleanup_table(table);
		return (false);
	}
	return (true);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: skeita <skeita@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/03 13:30:00 by skeita            #+#    #+#             */
/*   Updated: 2026/05/03 13:30:00 by skeita           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	is_digits_only(char *value)
{
	int	i;

	if (!value || value[0] == '\0')
		return (false);
	i = 0;
	while (value[i])
	{
		if (value[i] < '0' || '9' < value[i])
			return (false);
		i++;
	}
	return (true);
}

static long	ft_atol(char *value)
{
	int		i;
	long	result;

	i = 0;
	result = 0;
	while (value[i])
	{
		if (result > LONG_MAX / 10)
			return (-1);
		if (result == LONG_MAX / 10
			&& (long)(value[i] - '0') > LONG_MAX % 10)
			return (-1);
		result = (result * 10) + (value[i] - '0');
		i++;
	}
	return (result);
}

static int	parse_positive_int(char *value)
{
	long	number;

	if (!is_digits_only(value))
		return (-1);
	number = ft_atol(value);
	if (number <= 0 || INT_MAX < number)
		return (-1);
	return ((int)number);
}

bool	validate_args(int argc, char *argv[])
{
	int	i;

	if (argc < 5 || 6 < argc)
	{
		write(2, "Error\n", 6);
		return (false);
	}
	i = 1;
	while (i < argc)
	{
		if (parse_positive_int(argv[i]) == -1)
		{
			write(2, "Error\n", 6);
			return (false);
		}
		i++;
	}
	return (true);
}

int	parse_arg(char *value)
{
	return (parse_positive_int(value));
}

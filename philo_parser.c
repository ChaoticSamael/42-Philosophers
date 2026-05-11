/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_parser.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elangari <elangari@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 01:33:38 by nyxssa            #+#    #+#             */
/*   Updated: 2026/05/05 13:29:43 by elangari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	is_numeric_str(char *str)
{
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (0);
		str++;
	}
	return (1);
}

int	would_be_int(char *str)
{
	if (ft_strlen(str) > 10)
		return (0);
	if (ft_atol(str) > INT_MAX)
		return (0);
	if (ft_atoi(str) == 0)
		return (0);
	return (1);
}

int	check_args(int argc, char **argv)
{
	int	i;

	i = 1;
	if (argc < 5 || argc > 6)
	{
		printf("\033[31mInvalid number of parameters\033[0m\n");
		return (1);
	}
	while (i < argc)
	{
		if (!is_numeric_str(argv[i]) || !would_be_int(argv[i]))
		{
			printf("\033[31mInvalid parameters\033[0m\n");
			return (1);
		}
		i++;
	}
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elangari <elangari@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 15:02:04 by elangari          #+#    #+#             */
/*   Updated: 2026/05/11 15:02:52 by elangari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
		return (1);
	else
		return (0);
}

size_t	ft_strlen(const char *s)
{
	size_t	str_count;

	str_count = 0;
	while (s && *s != '\0')
	{
		str_count++;
		s++;
	}
	return (str_count);
}

int	ft_atoi(const char *nptr)
{
	int	neg;
	int	atoi_n;

	while (*nptr == 32 || (*nptr >= 9 && *nptr <= 13))
		nptr++;
	neg = 1;
	if (*nptr == 45)
	{
		neg = -1;
		nptr++;
	}
	else if (*nptr == 43)
		nptr++;
	atoi_n = 0;
	while (*nptr >= 48 && *nptr <= 57)
	{
		atoi_n = (*nptr - 48) + (atoi_n * 10);
		nptr++;
	}
	return (atoi_n * neg);
}

long	ft_atol(const char *nptr)
{
	int		neg;
	long	atol_n;

	while (*nptr == 32 || (*nptr >= 9 && *nptr <= 13))
		nptr++;
	neg = 1;
	if (*nptr == 45)
	{
		neg = -1;
		nptr++;
	}
	else if (*nptr == 43)
		nptr++;
	atol_n = 0;
	while (*nptr >= 48 && *nptr <= 57)
	{
		atol_n = (*nptr - 48) + (atol_n * 10);
		nptr++;
	}
	return (atol_n * neg);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_protected_vars_2.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elangari <elangari@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:55:54 by elangari          #+#    #+#             */
/*   Updated: 2026/05/11 15:00:36 by elangari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	add_to_int(t_prt_int *pv, int inc)
{
	pthread_mutex_lock(&pv->mutex);
	pv->var += inc;
	pthread_mutex_unlock(&pv->mutex);
}

void	add_to_long(t_prt_long *pv, long inc)
{
	pthread_mutex_lock(&pv->mutex);
	pv->var += inc;
	pthread_mutex_unlock(&pv->mutex);
}

void	p_print(int color, char *action, t_philo *philo_s)
{
	pthread_mutex_lock(&philo_s->d->print_m);
	if (!get_int(&philo_s->d->fork[0]))
		printf("\001\033[\002%dm%-20ld %d %s\001\033[0m\n", color,
			get_sim_time(philo_s->d), philo_s->id, action);
	pthread_mutex_unlock(&philo_s->d->print_m);
	return ;
}

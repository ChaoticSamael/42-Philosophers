/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_protected_vars_1.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elangari <elangari@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:59:43 by elangari          #+#    #+#             */
/*   Updated: 2026/05/11 15:00:19 by elangari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

int	get_int(t_prt_int *pv)
{
	int	tmp;

	pthread_mutex_lock(&pv->mutex);
	tmp = pv->var;
	pthread_mutex_unlock(&pv->mutex);
	return (tmp);
}

long	get_long(t_prt_long *pv)
{
	long	tmp;

	pthread_mutex_lock(&pv->mutex);
	tmp = pv->var;
	pthread_mutex_unlock(&pv->mutex);
	return (tmp);
}

int	set_int(t_prt_int *pv, int nv)
{
	int	tmp;

	pthread_mutex_lock(&pv->mutex);
	tmp = pv->var;
	pv->var = nv;
	pthread_mutex_unlock(&pv->mutex);
	return (tmp);
}

long	set_long(t_prt_long *pv, long nv)
{
	long	tmp;

	pthread_mutex_lock(&pv->mutex);
	tmp = pv->var;
	pv->var = nv;
	pthread_mutex_unlock(&pv->mutex);
	return (tmp);
}

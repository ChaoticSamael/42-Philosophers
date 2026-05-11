/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elangari <elangari@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:47:53 by elangari          #+#    #+#             */
/*   Updated: 2026/05/11 14:50:03 by elangari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	check_and_do(t_philo *philo_s, int duration)
{
	long	start_act;

	start_act = get_sim_time(philo_s->d);
	while (get_sim_time(philo_s->d) < (start_act + duration))
	{
		if (get_int(&philo_s->d->fork[0]))
			return ;
		usleep(800);
	}
}

void	pick_forks(t_philo *philo_s)
{
	if (!(philo_s->id % 2))
	{
		pthread_mutex_lock(&philo_s->fork_r->mutex);
		if (!philo_s->fork_r->var)
			return ;
		philo_s->fork_r->var = 0;
		p_print(GREEN, "has taken a fork", philo_s);
	}
	pthread_mutex_lock(&philo_s->fork_l->mutex);
	if (!philo_s->fork_l->var)
		return ;
	philo_s->fork_l->var = 0;
	p_print(GREEN, "has taken a fork", philo_s);
	if (philo_s->id % 2 && philo_s->d->number_of_philosophers > 1)
	{
		pthread_mutex_lock(&philo_s->fork_r->mutex);
		if (!philo_s->fork_r->var)
			return ;
		philo_s->fork_r->var = 0;
		p_print(GREEN, "has taken a fork", philo_s);
	}
	return ;
}

void	drop_forks(t_philo *philo_s)
{
	philo_s->fork_r->var = 1;
	philo_s->fork_l->var = 1;
	pthread_mutex_unlock(&philo_s->fork_l->mutex);
	if (philo_s->d->number_of_philosophers > 1)
		pthread_mutex_unlock(&philo_s->fork_r->mutex);
	return ;
}

void	*routine(void *philo_tmp)
{
	t_philo	*philo_s;

	philo_s = (t_philo *)philo_tmp;
	if (philo_s->id % 2)
		usleep(philo_s->d->time_to_eat / 2);
	while (!get_int(&philo_s->d->fork[0]))
	{
		pick_forks(philo_s);
		if (philo_s->d->number_of_philosophers == 1)
			break ;
		p_print(ORANGE, "is eating", philo_s);
		set_long(&philo_s->d->last_ate[philo_s->id - 1],
			get_sim_time(philo_s->d));
		check_and_do(philo_s, philo_s->d->time_to_eat);
		drop_forks(philo_s);
		if (philo_s->d->number_of_times_each_philosopher_must_eat
			&& ++(philo_s->ate_times)
			== philo_s->d->number_of_times_each_philosopher_must_eat)
			add_to_int(&philo_s->d->full, 1);
		p_print(BLUE, "is sleeping", philo_s);
		check_and_do(philo_s, philo_s->d->time_to_sleep);
		p_print(PURPLE, "is thinking", philo_s);
		usleep(800);
	}
	return (NULL);
}

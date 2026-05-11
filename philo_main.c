/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elangari <elangari@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:47:35 by elangari          #+#    #+#             */
/*   Updated: 2026/05/11 22:50:44 by elangari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

static void	p_print_death(t_philo *philo_tmp, int i)
{
	pthread_mutex_lock(&philo_tmp->d->print_m);
	printf("\001\033[31m\002%-20ld %d is dead\001\033[0m\002\n",
		get_sim_time(philo_tmp->d), i);
	pthread_mutex_unlock(&philo_tmp->d->print_m);
}

void	*monitoring(void *philo_s)
{
	t_philo	*philo_tmp;
	int		i;

	i = 0;
	philo_tmp = (t_philo *)philo_s;
	(void)philo_tmp;
	while (!philo_tmp->d->start)
		usleep(1);
	while (!get_int(&philo_tmp->d->fork[0]))
	{
		if (++i == philo_tmp[0].d->number_of_philosophers + 1)
			i = 1;
		if ((get_long(&philo_tmp[i].d->last_ate[i - 1])
				+ philo_tmp[i].d->time_to_die) <= get_sim_time(philo_tmp->d))
		{
			set_int(&philo_tmp->d->fork[0], 1);
			p_print_death(philo_tmp, i);
		}
		if (get_int(&philo_tmp->d->full)
			== philo_tmp->d->number_of_philosophers)
			set_int(&philo_tmp->d->fork[0], 1);
		usleep(800);
	}
	return (NULL);
}

void	join_philos(t_data *ctx)
{
	int	i;

	i = 0;
	while (i <= ctx->number_of_philosophers && ctx->philos[i])
	{
		if (pthread_join(ctx->philos[i], NULL))
			printf("Failed to join thread\n");
		i++;
	}
}

static void	destroy_mutex(t_data *ctx)
{
	int	i;

	i = 0;
	while (i <= ctx->number_of_philosophers)
	{
		pthread_mutex_destroy(&ctx->fork[i].mutex);
		i++;
	}
	pthread_mutex_destroy(&ctx->print_m);
	pthread_mutex_destroy(&ctx->full.mutex);
	i = -1;
	while (++i < ctx->number_of_philosophers)
		pthread_mutex_destroy(&ctx->last_ate[i].mutex);
	return ;
}

int	main(int argc, char **argv)
{
	t_data	ctx;
	t_philo	*philo_s;

	(void)argc;
	if (check_args(argc, argv))
		return (1);
	if (ctx_init(&ctx, argc, argv))
		return (1);
	if (!create_mutex(&ctx))
	{
		philo_s = malloc((ctx.number_of_philosophers + 1) * sizeof(t_philo));
		if (!philo_s)
			printf("Failed malloc\n");
		else
		{
			create_philos(&ctx, philo_s);
			join_philos(&ctx);
		}
		destroy_mutex(&ctx);
		free(philo_s);
	}
	free(ctx.philos);
	free(ctx.fork);
	free(ctx.last_ate);
	return (0);
}

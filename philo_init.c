/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elangari <elangari@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:47:39 by elangari          #+#    #+#             */
/*   Updated: 2026/05/11 15:13:55 by elangari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

//protect mallocs

void	ctx_init(t_data *ctx, int argc, char **argv)
{
	ctx->start_time = get_actual_time();
	ctx->number_of_philosophers = ft_atoi(argv[1]);
	ctx->time_to_die = ft_atoi(argv[2]);
	ctx->time_to_eat = ft_atoi(argv[3]);
	ctx->time_to_sleep = ft_atoi(argv[4]);
	if (argc == 6)
		ctx->number_of_times_each_philosopher_must_eat = ft_atoi(argv[5]);
	else
		ctx->number_of_times_each_philosopher_must_eat = 0;
	ctx->fork = malloc((ctx->number_of_philosophers + 1) * sizeof(t_prt_int));
	if (!ctx->fork)
		printf("Failed malloc\n");//
	ctx->last_ate = malloc((ctx->number_of_philosophers) * sizeof(t_prt_long));
	if (!ctx->last_ate)
		printf("Failed malloc\n");//	
	ctx->fork[0].var = 0;
	ctx->start = 0;
	return ;
}

void	create_mutex(t_data *ctx)
{
	int	mutex_i;

	mutex_i = 0;
	while (mutex_i <= ctx->number_of_philosophers)
	{
		ctx->fork[mutex_i].var = 1;
		if (pthread_mutex_init(&ctx->fork[mutex_i].mutex, NULL))
		{
			//print, free & exit
			printf("\033[31mFailed creating mutex %d\033[0m\n", mutex_i);
		}
		mutex_i++;
	}
	ctx->fork[0].var = 0;
	ctx->full.var = 0;
	pthread_mutex_init(&ctx->full.mutex, NULL);
	pthread_mutex_init(&ctx->print_m, NULL);
	return ;
}

void	monitoring_thread_init(t_philo *philo_s)
{
	philo_s->id = 0;
	philo_s->fork_l = NULL;
	philo_s->fork_r = NULL;
	if (pthread_create(philo_s->d->philos, NULL, &monitoring, (void *)philo_s))
		printf("\033[31mFailed creating monitoring thread\033[0m\n");
	return ;
}

void	create_philos(t_data *ctx, t_philo *philo_s)
{
	int		philo_i;

	philo_i = 1;
	ctx->philos = malloc((ctx->number_of_philosophers + 1) * sizeof(pthread_t));
	if (!ctx->philos)
		printf("\033[31mFailed malloc\033[0m\n");
	// philo_s = malloc((ctx->number_of_philosophers + 1) * sizeof(t_philo));
	// if (!philo_s)
		// printf("\033[31mFailed malloc\033[0m\n");
		//print, free & exit
	philo_s->d = ctx;
	monitoring_thread_init(philo_s);
	philo_s++;
	while (philo_i <= ctx->number_of_philosophers)
	{
		philo_s->d = ctx;
		philo_s->id = philo_i;
		philo_s->fork_l = &(ctx->fork[philo_i]);
		if (philo_i == ctx->number_of_philosophers)
			philo_s->fork_r = &ctx->fork[1];
		else
			philo_s->fork_r = &(ctx->fork[((philo_i + 1))]);
		philo_s->d->last_ate[philo_i - 1].var = 0;
		pthread_mutex_init(&philo_s->d->last_ate[philo_i - 1].mutex, NULL);
		philo_s->ate_times = 0;
		if (pthread_create(&ctx->philos[philo_i], NULL, &routine, (void *)philo_s))
		{
			//print, free & exit
			printf("\033[31mFailed creating thread %d\033[0m\n", philo_i);
		}
		philo_i++;
		philo_s++;
	}
	ctx->start = 1;
	return ;
}

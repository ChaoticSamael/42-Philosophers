/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elangari <elangari@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 14:48:09 by elangari          #+#    #+#             */
/*   Updated: 2026/05/11 15:04:49 by elangari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <pthread.h>
#include <limits.h>
#include <sys/time.h>

// philos[0] = monitoring_thread
// fork[0] = is_dead/stop w/mutex;

enum	e_color
{
	RED = 31,
	GREEN = 32,
	ORANGE = 33,
	PURPLE = 35,
	BLUE = 36
};

typedef struct s_prt_int
{
	int				var;
	pthread_mutex_t	mutex;
}				t_prt_int;

typedef struct s_prt_long
{
	long			var;
	pthread_mutex_t	mutex;
}				t_prt_long;

typedef struct s_data
{
	int				start;
	long			start_time;
	int				number_of_philosophers;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				number_of_times_each_philosopher_must_eat;
	pthread_t		*philos;
	t_prt_int		*fork;
	t_prt_long		*last_ate;
	t_prt_int		full;
	pthread_mutex_t	print_m;
}				t_data;

typedef struct s_philo
{
	int				id;
	pthread_t		*philo;
	t_prt_int		*fork_r;
	t_prt_int		*fork_l;
	int				ate_times;
	t_data			*d;
}				t_philo;

//Utils
int		ft_isdigit(int c);
size_t	ft_strlen(const char *s);
int		ft_atoi(const char *nptr);
long	ft_atol(const char *nptr);

//Time utils
long	get_actual_time(void);
long	get_sim_time(t_data *ctx);

//Parser
int		is_numeric_str(char *str);
int		would_be_int(char *str);
int		check_args(int argc, char **argv);

//Init
void	create_mutex(t_data *ctx);
void	monitoring_thread_init(t_philo *philo_s);
void	create_philos(t_data *ctx, t_philo *philo_s);
void	ctx_init(t_data *ctx, int argc, char **argv);

//Protected variables
int		get_int(t_prt_int *pv);
long	get_long(t_prt_long *pv);
int		set_int(t_prt_int *pv, int nv);
long	set_long(t_prt_long *pv, long nv);
void	add_to_int(t_prt_int *pv, int inc);
void	p_print(int color, char *action, t_philo *philo_s);

//Routine
void	*routine(void *philo_tmp);
void	join_philos(t_data *ctx);
void	*monitoring(void *philo_s);
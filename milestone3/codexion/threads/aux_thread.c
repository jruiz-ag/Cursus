/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aux_thread.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:26:39 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/10 21:27:26 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	safe_exit(t_organisation *org, int id, int d1, int d2)
{
	t_config	*config;

	config = (t_config *)org->config;
	if ((config->number_of_coders == 1) && (d2 == -2))
	{
		usleep(config->time_to_burnout * 1000);
		pthread_mutex_lock(org->sensitive);
	}
	if (config->scheduler == 0)
		ft_fifo(1, id, org);
	if (d1 != -1)
		pthread_mutex_unlock(org->dongles[d1].dongle);
	if ((d2 != -1) && (config->number_of_coders > 1))
		pthread_mutex_unlock(org->dongles[d2].dongle);
	pthread_mutex_unlock(org->sensitive);
	return (-1);
}

static void	wait_loop(int id, t_organisation *org, int d1,
	int (*func)(int, int, t_organisation *))
{
	pthread_mutex_t	*sensitive;
	t_dongles		*dongle;
	t_coders		*coder;
	t_config		*config;
	int				cdown;

	sensitive = org->sensitive;
	dongle = &org->dongles[d1];
	coder = &org->coders[id];
	config = (t_config *)org->config;
	cdown = config->dongle_cooldown;
	while (((org->dongles[d1].in_use) && (coder->kill == 0))
		|| ((func(id, d1, org)) && (coder->kill == 0)))
		dongle_wait(sensitive);
	while ((dongle->last_use != -1) && (dongle->last_use + cdown) > ft_time())
	{
		dongle_wait(sensitive);
		if (coder->kill == 1)
			return ;
	}
}

static void	dongle_assign(t_coders **coder, int id,
	t_config **config, t_organisation *org)
{
	*config = (t_config *)org->config;
	*coder = &org->coders[id];
}

int	take_dongle(t_organisation *org, int id, int d1, int d2)
{
	t_coders	*coder;
	t_config	*config;
	int			(*func)(int, int, t_organisation *);

	dongle_assign(&coder, id, &config, org);
	pthread_mutex_lock(org->sensitive);
	if (config->scheduler == 1)
		func = is_after_edf;
	else
	{
		func = is_after_fifo;
		if (d2 == -1)
			ft_fifo(0, id, org);
	}
	wait_loop(id, org, d1, func);
	org->dongles[d1].in_use = 1;
	pthread_mutex_unlock(org->sensitive);
	pthread_mutex_lock(org->dongles[d1].dongle);
	pthread_mutex_lock(org->sensitive);
	if (coder->kill == 1)
		return (safe_exit(org, id, d1, d2));
	printf("%ld %d has taken a dongle\n", ft_time() - org->ref_time, id + 1);
	pthread_mutex_unlock(org->sensitive);
	return (0);
}

int	is_alive(t_coders *coder, t_organisation *org)
{
	pthread_mutex_lock(org->sensitive);
	if ((coder->compiles_left > 0) && (coder->kill == 0))
	{
		pthread_mutex_unlock(org->sensitive);
		return (1);
	}
	pthread_mutex_unlock(org->sensitive);
	return (0);
}

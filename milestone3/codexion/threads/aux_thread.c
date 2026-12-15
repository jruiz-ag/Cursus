/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aux_thread.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:26:39 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/15 17:26:34 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	safe_exit(t_organisation *org, int id, int d1, int d2)
{
	t_config	*config;

	config = (t_config *)org->config;
	if ((config->number_of_coders == 1) && (d2 == -2))
	{
		usleep((long)config->time_to_burnout * 1000);
		pthread_mutex_lock(org->sensitive);
	}
	if (d1 != -1)
	{
		ft_add(1, id, org, d1);
		pthread_mutex_unlock(org->dongles[d1].dongle);
	}
	if ((d2 != -1) && (config->number_of_coders > 1))
	{
		ft_add(1, id, org, d2);
		pthread_mutex_unlock(org->dongles[d2].dongle);
	}
	pthread_mutex_unlock(org->sensitive);
	return (-1);
}

static int	is_my_turn(int id, t_organisation *org, int d1, int d2)
{
	t_dongles		*d_1;
	t_dongles		*d_2;
	int				cdown;
	int				(*func)(int, int, t_organisation *);

	d_1 = &org->dongles[d1];
	d_2 = &org->dongles[d2];
	cdown = ((t_config *)org->config)->dongle_cooldown;
	if (((t_config *)org->config)->scheduler == 1)
		func = is_after_edf;
	else
		func = is_after_fifo;
	if (d_1->in_use || d_2->in_use)
		return (0);
	if (func(id, d1, org) || func(id, d2, org))
		return (0);
	if ((d_1->last_use != -1) && (d_1->last_use + cdown) > ft_time())
		return (0);
	if ((d_2->last_use != -1) && (d_2->last_use + cdown) > ft_time())
		return (0);
	return (1);
}

static void	dongle_assign(t_coders **coder, int id,
	t_config **config, t_organisation *org)
{
	*config = (t_config *)org->config;
	*coder = &org->coders[id];
}

int	take_dongles(t_organisation *org, int id, int d1, int d2)
{
	t_coders	*coder;
	t_config	*config;

	dongle_assign(&coder, id, &config, org);
	pthread_mutex_lock(org->sensitive);
	ft_add(0, id, org, d1);
	ft_add(0, id, org, d2);
	while (!(is_my_turn(id, org, d1, d2)) && coder->kill != 1)
		dongle_wait(org->sensitive);
	org->dongles[d1].in_use = 1;
	org->dongles[d2].in_use = 1;
	pthread_mutex_unlock(org->sensitive);
	pthread_mutex_lock(org->dongles[d1].dongle);
	pthread_mutex_lock(org->dongles[d2].dongle);
	pthread_mutex_lock(org->sensitive);
	if (coder->kill == 1)
		return (safe_exit(org, id, d1, d2));
	printf("%ld %d has taken a dongle\n", ft_time() - org->ref_time, id + 1);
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

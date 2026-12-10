/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aux_thread.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 13:26:39 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/09 13:59:51 by jruiz-ag         ###   ########.fr       */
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

void	wait_loop(pthread_mutex_t *sensitive)
{
	pthread_mutex_unlock(sensitive);
	usleep(500);
	pthread_mutex_lock(sensitive);
}

int	take_dongle(t_organisation *org, int id, int d1, int d2)
{
	t_coders	*coder;
	t_config	*config;
	int			(*func)(int, int, t_organisation *);

	config = (t_config *)org->config;
	coder = &org->coders[id];
	pthread_mutex_lock(org->sensitive);
	if (config->scheduler == 1)
		func = is_after_edf;
	else
	{
		func = is_after_fifo;
		if (d2 == -1)
			ft_fifo(0, id, org);
	}
	while ((func(id, d1, org)) && (coder->kill == 0))
		wait_loop(org->sensitive);
	pthread_mutex_unlock(org->sensitive);
	pthread_mutex_lock(org->dongles[d1].dongle);
	pthread_mutex_lock(org->sensitive);
	if (coder->kill == 1)
		return (safe_exit(org, id, d1, d2));
	printf("%d %d has taken a dongle\n", ft_time() - org->ref_time, id + 1);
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

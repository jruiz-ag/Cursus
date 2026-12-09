/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launch.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:37:40 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/04 13:05:09 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	*loop(void *arg)
{
	t_coders		*coder;
	t_organisation	*org;
	t_config		*config;
	int				d1, d2, id, time_out;
	struct timespec ts;

	coder = (t_coders *)arg;
	org = (t_organisation *)coder->org;
	id = coder->id;
	config = (t_config *)coder->config;
	d1 = (id) % config->number_of_coders;
	d2 = (id + 1) % config->number_of_coders;
	if (d1 > d2)
	{
		time_out = d1;
		d1 = d2;
		d2 = id;
	}
	pthread_mutex_lock(org->sensitive);
	while ((coder->compiles_left > 0) && (coder->kill==0))
	{
		pthread_mutex_unlock(org->sensitive);
		if (config->scheduler == 1)
		{
			pthread_mutex_lock(org->sensitive);
			while((is_after_edf(id, d1, org)) && (coder->kill==0))
			{
				pthread_mutex_unlock(org->sensitive);
				usleep(500);
				pthread_mutex_lock(org->sensitive);
			}
			pthread_mutex_unlock(org->sensitive);
		}
		else
		{
			pthread_mutex_lock(org->sensitive);
			ft_fifo(0, id, org);
			while (is_after_fifo(id, d1, org)&& (coder->kill==0))
			{
				pthread_mutex_unlock(org->sensitive);
				usleep(500);
				pthread_mutex_lock(org->sensitive);
			}
			pthread_mutex_unlock(org->sensitive);
		}
		pthread_mutex_lock(org->dongles[d1].dongle);
		pthread_mutex_lock(org->sensitive);
		if (coder->kill == 1)
		{			
			ft_fifo(1, id, org);
			pthread_mutex_unlock(org->dongles[d1].dongle);
			pthread_mutex_unlock(org->sensitive);
			return (NULL);
		}
		printf("%d %d has taken a dongle\n", ft_time() - org->ref_time, id + 1);
		pthread_mutex_unlock(org->sensitive);
		if (config->number_of_coders > 1)
		{
			if (config->scheduler == 1)
			{
				pthread_mutex_lock(org->sensitive);
				while((is_after_edf(id, d2, org)) && (coder->kill==0))
				{
					pthread_mutex_unlock(org->sensitive);
					usleep(500);
					pthread_mutex_lock(org->sensitive);
				}
				pthread_mutex_unlock(org->sensitive);
			}
			else
			{
				pthread_mutex_lock(org->sensitive);
				while (is_after_fifo(id, d2, org) && (coder->kill==0))
				{
					pthread_mutex_unlock(org->sensitive);
					usleep(500);
					pthread_mutex_lock(org->sensitive);
				}
				pthread_mutex_unlock(org->sensitive);
			}
			pthread_mutex_lock(org->dongles[d2].dongle);
		}
		else
		{
			pthread_mutex_lock(org->sensitive);
			time_out = config->time_to_burnout + ft_time();
			time_out = time_out - coder->last_compile + 2;
			pthread_mutex_unlock(org->sensitive);
			ts = ft_set_timeout(time_out);
			pthread_cond_timedwait(org->dongles[d1].cond, org->dongles[d1].dongle, 
								   &ts);
		}
		pthread_mutex_lock(org->sensitive);
		if (coder->kill == 1)
		{
			ft_fifo(1, id, org);
			pthread_mutex_unlock(org->dongles[d1].dongle);
			if (config->number_of_coders > 1)
				pthread_mutex_unlock(org->dongles[d2].dongle);
			pthread_mutex_unlock(org->sensitive);
			return (NULL);
		}
		printf("%d %d has taken a dongle\n", ft_time() - org->ref_time, id + 1);
		ft_fifo(1, id, org);
		printf("%d %d is compiling\n", ft_time() - org->ref_time, id + 1);
		coder->last_compile = ft_time();
		pthread_mutex_unlock(org->sensitive);
		usleep(config->time_to_compile * 1000);
		pthread_mutex_unlock(org->dongles[d1].dongle);
		pthread_mutex_unlock(org->dongles[d2].dongle);
		pthread_mutex_lock(org->sensitive);
		if (coder->kill == 1)
		{
			pthread_mutex_unlock(org->sensitive);
			return (NULL);
		}
		printf("%d %d is debugging\n", ft_time() - org->ref_time, id + 1);
		pthread_mutex_unlock(org->sensitive);
		usleep(config->time_to_debug * 1000);
		pthread_mutex_lock(org->sensitive);
		if (coder->kill == 1)
		{
			pthread_mutex_unlock(org->sensitive);
			return (NULL);
		}
		printf("%d %d is refactoring\n", ft_time() - org->ref_time, id + 1);
		pthread_mutex_unlock(org->sensitive);
		usleep(config->time_to_refactor * 1000);
		pthread_mutex_lock(org->sensitive);
		--coder->compiles_left;
	}
	pthread_mutex_unlock(org->sensitive);
	return (NULL);
}



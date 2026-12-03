/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launch.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:37:40 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/03 19:28:12 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void		ft_fifo(int type, int id, t_organisation *org)
{
	int	cont;
	int	idx;

	cont = 0;
	if (type == 0)
	{
		while (cont < (org->config->number_of_coders - 1) && org->heap[cont] != -1)
			++cont;
		org->heap[cont] = id;
	}
	else if(type == 1)
	{
		while (cont < org->config->number_of_coders)
		{
			if (org->heap[cont] == id)
			{
				idx = cont;
				while (idx < (org->config->number_of_coders - 1))
				{
					org->heap[idx] = org->heap[idx + 1];
					++idx;
				}
				org->heap[idx] = -1;
				break;
			}
			++cont;
		}
	}
}

int			is_after_fifo(int id, int dg, t_organisation *org)
{
	int	to_find;
	int	cont;

	if (org->config->number_of_coders == 1)
		return (0);
	if (dg == id)
		to_find = id - 1;
	else
		to_find = dg;
	if (to_find == -1)
		to_find += org->config->number_of_coders;
	else
		to_find %= org->config->number_of_coders;
	cont = 0;
	while(cont < org->config->number_of_coders)
	{
		if (org->heap[cont] == to_find)
			return (1);
		else if (org->heap[cont] == id)
			return (0);
		cont++;
	}
	return (0);
}

int			is_after_edf(int id, int dg, t_organisation *org)
{
	int	to_find;
	int edf1, edf2;

	if (dg == id)
		to_find = id - 1;
	else
		to_find = dg;
	if (to_find == -1)
		to_find += org->config->number_of_coders;
	else
		to_find %= org->config->number_of_coders;
	edf1 = org->coders[id].last_compile;
	edf2 = org->coders[to_find].last_compile;
	if (org->coders[to_find].compiles_left == 0)
		return (0);
	return (edf1 > edf2);
}

/**
 * @brief Perform the activity of each thread.
 * @param arg An anonymous pointer of the number of thread received.
 */
static void	*loop(void *arg)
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


static void control_burnout(t_organisation org, t_config *config)
{
	int	cont;
	int i;
	int	flag;
	int	total;

	flag = 0;	
	while(flag == 0)
	{
		usleep(500);
		cont = 0;
		total = 0;
		while(cont < config->number_of_coders)
		{
			pthread_mutex_lock(org.sensitive);
			if (org.coders[cont].compiles_left != 0)
			{
				if ((ft_time() - org.coders[cont].last_compile) > 
					config->time_to_burnout)
				{
					printf("%d %d burned out\n", ft_time() - org.ref_time, cont + 1);
					i = 0;
					while(i < config->number_of_coders)
						org.coders[i++].kill = 1;
					flag = 1;
					pthread_mutex_unlock(org.sensitive);
					break;
				}
			}
			if (org.coders[cont].compiles_left == 0)
				++total;
			pthread_mutex_unlock(org.sensitive);
			cont++;
		}
		if (total == config->number_of_coders)
		{
			i = 0;
			pthread_mutex_lock(org.sensitive);
			while(i < config->number_of_coders)
				org.coders[i++].kill = 1;
			printf("All coders complete the required compiles. Well done!\n");
			pthread_mutex_unlock(org.sensitive);
			flag = 1;
			
		}
	}
}

void	launch(t_organisation *organisation, t_config *config)
{
	int	cont;

	pthread_mutex_lock(organisation->sensitive);
	cont = 0;
	while (cont < config->number_of_coders)
	{
		pthread_create(organisation->coders[cont].coder, NULL,
					   &loop, &organisation->coders[cont]);
		++cont;
	}
	organisation->ref_time = ft_time();
	cont = 0;
	while (cont < config->number_of_coders)
	{
		organisation->coders[cont].last_compile = ft_time();
		organisation->dongles[cont++].last_use = ft_time();
	}
	pthread_mutex_unlock(organisation->sensitive);
	control_burnout(*organisation, config);
	cont = 0;
	while (cont < config->number_of_coders)
		pthread_join(organisation->coders[cont++].coder[0], NULL);
}

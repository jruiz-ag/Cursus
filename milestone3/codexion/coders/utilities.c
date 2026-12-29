/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utilities.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 02:09:26 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 17:16:45 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	swap_requests(t_request *r1, t_request *r2)
{
	int	coder_aux;
	int	seq_aux;
	int	dead_aux;

	coder_aux = r1->coder_id;
	seq_aux = r1->sequence;
	dead_aux = r1->deadline;
	r1->coder_id = r2->coder_id;
	r1->sequence = r2->sequence;
	r1->deadline = r2->deadline;
	r2->coder_id = coder_aux;
	r2->sequence = seq_aux;
	r2->deadline = dead_aux;
}

int	min(long n1, int n2)
{
	if (((int)n1 < n2) && ((int)n1 >= 0))
		return ((int)n1);
	return (n2);
}

void	idx_dongles(t_organisation *org, int id, int *d1, int *d2)
{
	t_config	*config;
	int			temp;

	config = (t_config *)org->config;
	*d1 = (id) % config->number_of_coders;
	*d2 = (id + 1) % config->number_of_coders;
	if (*d1 > *d2)
	{
		temp = *d1;
		*d1 = *d2;
		*d2 = temp;
	}
}

int	acquire_dongles(t_organisation *org, int id, int d1, int d2)
{
	t_coders	*coder;

	coder = &org->coders[id];
	pthread_mutex_lock(org->sensitive);
	if (coder->kill == 1)
		return (safe_exit(org, -1, -1));
	push(org, id);
	dongle_wait(org, id);
	if (coder->kill == 1)
		return (safe_exit(org, -1, -1));
	pthread_mutex_unlock(org->sensitive);
	pthread_mutex_lock(org->dongles[d1].dongle);
	pthread_mutex_lock(org->dongles[d2].dongle);
	pthread_mutex_lock(org->sensitive);
	if (coder->kill == 1)
		return (safe_exit(org, d1, d2));
	printf("%ld %d has taken a dongle\n", now_ms() - org->ref_time, id + 1);
	printf("%ld %d has taken a dongle\n", now_ms() - org->ref_time, id + 1);
	pthread_mutex_unlock(org->sensitive);
	return (0);
}

int	coder_should_continue(t_organisation *org, t_coders *coder)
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

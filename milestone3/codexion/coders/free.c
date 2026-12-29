/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:39:38 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 16:18:03 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	free_org(t_organisation *organisation, t_config *config)
{
	int	cont;

	cont = 0;
	while (cont < config->number_of_coders)
	{
		pthread_mutex_destroy(organisation->dongles[cont].dongle);
		pthread_cond_destroy(organisation->dongles[cont++].cond);
	}
	pthread_mutex_destroy(organisation->sensitive);
	free(organisation->sensitive);
	free(organisation->coders[0].coder);
	free(organisation->coders);
	free(organisation->dongles[0].dongle);
	free(organisation->dongles[0].cond);
	free(organisation->queue->items);
	free(organisation->dongles);
}

int	clear(t_allocator *to_clean)
{
	if (to_clean->info_coders)
		free(to_clean->info_coders);
	if (to_clean->info_dongles)
		free(to_clean->info_dongles);
	if (to_clean->coders)
		free(to_clean->coders);
	if (to_clean->dongles)
		free(to_clean->dongles);
	if (to_clean->sensitive)
		free(to_clean->sensitive);
	if (to_clean->cond)
		free(to_clean->cond);
	return (-1);
}

int	safe_exit(t_organisation *org, int d1, int d2)
{
	t_config	*config;

	config = (t_config *)org->config;
	if ((config->number_of_coders == 1) && (d2 == -2))
	{
		usleep((long)config->time_to_burnout * 1000);
		pthread_mutex_lock(org->sensitive);
	}
	if (d1 != -1)
		pthread_mutex_unlock(org->dongles[d1].dongle);
	if ((d2 != -1) && (config->number_of_coders > 1))
		pthread_mutex_unlock(org->dongles[d2].dongle);
	pthread_mutex_unlock(org->sensitive);
	return (-1);
}

void	free_dongles(t_organisation *org, int id)
{
	int	d1;
	int	d2;

	idx_dongles(org, id, &d1, &d2);
	org->dongles[d1].last_use = now_ms();
	pthread_mutex_unlock(org->dongles[d1].dongle);
	org->dongles[d1].in_use = 0;
	org->dongles[d2].last_use = now_ms();
	pthread_mutex_unlock(org->dongles[d2].dongle);
	org->dongles[d2].in_use = 0;
	org->coders[id].granted = 0;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arbiter.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:26:45 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 17:00:16 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/**
 * @brief Evaluate is a dongle is ready to be used.
 * @param org Pointer to the information about thread management.
 * @param dong Index of the requested dongle.
 * @param actual_time Time in ms to control if the cooldown is finished.
 * @return 1 if it's ready, 0 in other case.
 */
static int	is_ready(t_organisation *org, int dong, long actual_time)
{
	long	last_ref;
	int		cooldown;

	last_ref = org->dongles[dong].last_use;
	cooldown = org->config->dongle_cooldown;
	if ((last_ref + cooldown) <= actual_time && !(org->dongles[dong].in_use))
		return (1);
	return (0);
}

/**
 * @brief Evaluate if a request is better compared to the best previous one.
 * @param org Pointer to the information about thread management.
 * @param request Pointer to the new request.
 * @param best Best previous one request that is going to be compared.
 * @return 1 if it's better, 0 in other case.
 */
static int	is_better(t_organisation *org, t_request *request, int best)
{
	t_request	*prev_best;

	if (best == -1)
		return (1);
	prev_best = &org->queue->items[best];
	if ((org->config->scheduler == 0)
		&& (request->sequence < prev_best->sequence))
		return (1);
	if (org->config->scheduler == 1)
	{
		if (request->deadline == prev_best->deadline)
			return (request->sequence < prev_best->sequence);
		return (request->deadline < prev_best->deadline);
	}
	return (0);
}

int	find_best(t_organisation *org, int best)
{
	int		id;
	int		d1;
	int		d2;
	int		cont;
	long	act_time;

	cont = 0;
	act_time = now_ms();
	while (cont < org->queue->size)
	{
		id = org->queue->items[cont].coder_id;
		cont++;
		idx_dongles(org, id, &d1, &d2);
		if (!(is_ready(org, d1, act_time) && is_ready(org, d2, act_time)))
			continue ;
		if ((org->config->scheduler == 1) && org->first_wave)
			if (id % 2 == 1)
				continue ;
		if (is_better(org, &org->queue->items[cont - 1], best))
			best = cont - 1;
	}
	if (best == -1)
		return (-1);
	return (org->queue->items[best].coder_id);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 21:05:51 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 17:06:35 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/**
 * @brief Evaluate two requests to control if the first one is more important.
 * @param org Pointer to the information about thread management.
 * @param idx1 Index of the first request to be compared.
 * @param idx2 Index of the second request to be compared.
 * @return 1 if the first request is more important, 0 in other case.
 */
static int	is_before(t_organisation *org, int idx1, int idx2)
{
	t_queue		*queue;
	t_request	*son;
	t_request	*dad;

	queue = org->queue;
	son = &queue->items[idx1];
	dad = &queue->items[idx2];
	if (org->config->scheduler == 0)
		return (son->sequence < dad->sequence);
	if (son->deadline == dad->deadline)
		return (son->sequence < dad->sequence);
	return (son->deadline < dad->deadline);
}

/**
 * @brief Make a request the father of its branch in the min-heap.
 * @param org Pointer to the information about thread management.
 * @param idx Index of the request to swap to become the father of its branch.
 */
static void	sift_up(t_organisation *org, int idx)
{
	t_queue	*queue;
	int		parent;

	queue = org->queue;
	parent = (idx - 1) / 2;
	while (idx > 0)
	{
		parent = (idx - 1) / 2;
		if (!is_before(org, idx, parent))
			break ;
		swap_requests(&queue->items[idx], &queue->items[parent]);
		idx = parent;
	}
}

/**
 * @brief Make a request the son of its branch in the min-heap.
 * @param org Pointer to the information about thread management.
 * @param idx Index of the request to swap to become the son of its branch.
 */
static void	sift_down(t_organisation *org, int idx)
{
	t_queue	*queue;
	int		son_priority;

	queue = org->queue;
	while (((idx * 2) + 1) < queue->size)
	{
		son_priority = (idx * 2) + 1;
		if ((((idx * 2) + 2) < queue->size)
			&& (is_before(org, (idx * 2) + 2, (idx * 2) + 1)))
			son_priority = (idx * 2) + 2;
		if (!is_before(org, son_priority, idx))
			break ;
		swap_requests(&queue->items[idx], &queue->items[son_priority]);
		idx = son_priority;
	}
}

void	push(t_organisation *org, int id)
{
	int			idx;
	int			to_burn;
	t_queue		*queue;
	t_coders	*coder;

	coder = &org->coders[id];
	queue = org->queue;
	to_burn = org->config->time_to_burnout;
	queue->items[queue->size].coder_id = id;
	queue->items[queue->size].sequence = org->next_sequence++;
	queue->items[queue->size].deadline = coder->last_compile + to_burn;
	queue->size++;
	idx = queue->size;
	sift_up(org, idx - 1);
}

void	pop(t_organisation *org, int id)
{
	int			cont;
	t_request	*items;

	items = org->queue->items;
	cont = 0;
	while (cont < org->queue->size)
	{
		if (items[cont].coder_id == id)
		{
			items[cont].coder_id = items[org->queue->size - 1].coder_id;
			items[cont].sequence = items[org->queue->size - 1].sequence;
			items[cont].deadline = items[org->queue->size - 1].deadline;
			break ;
		}
		++cont;
	}
	items[org->queue->size - 1].coder_id = -1;
	items[org->queue->size - 1].sequence = -1;
	items[org->queue->size - 1].deadline = -1;
	if (cont == --org->queue->size)
		return ;
	if (cont > 0 && is_before(org, cont, (cont - 1) / 2))
		sift_up(org, cont);
	else
		sift_down(org, cont);
}

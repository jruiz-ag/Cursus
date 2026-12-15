/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:26:45 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/15 18:08:59 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	ft_add(int type, int id, t_organisation *org, int dongle)
{
	int	cont;
	int	*heap;

	heap = org->dongles[dongle].heap;
	cont = 0;
	if (type == 0)
	{
		if (heap[0] != -1)
			cont = 1;
		heap[cont] = id;
		return ;
	}
	if (heap[0] == id)
		heap[0] = heap[1];
	heap[1] = -1;
}

int	is_after_fifo(int id, int dg, t_organisation *org)
{
	int	to_find;
	int	*heap;

	heap = org->dongles[dg].heap;
	if (dg == id)
		to_find = id - 1;
	else
		to_find = dg;
	if (to_find == -1)
		to_find += org->config->number_of_coders;
	else
		to_find %= org->config->number_of_coders;
	if ((heap[0] == to_find) && (org->config->number_of_coders != 1))
		return (1);
	return (0);
}

static int	first_wave_wait(t_coders *c1, t_coders *c2, t_organisation *org)
{
	if (ft_time() - org->ref_time >= 5)
		return (0);
	if ((c1->id % 2) != (c2->id % 2))
		return (c1->id % 2 == 1);
	return (c1->id > c2->id);
}

int	is_after_edf(int id, int dg, t_organisation *org)
{
	int			to_find;
	int			n_coders;
	t_coders	*coder_1;
	t_coders	*coder_2;

	n_coders = org->config->number_of_coders;
	if (dg == id)
		to_find = id - 1;
	else
		to_find = dg;
	to_find = (to_find + n_coders) % n_coders;
	coder_1 = &org->coders[id];
	coder_2 = &org->coders[to_find];
	if (first_wave_wait(coder_1, coder_2, org))
		return (1);
	if (!(org->dongles[dg].heap[0] == to_find
			|| org->dongles[dg].heap[1] == to_find))
		return (0);
	if (coder_1->last_compile == coder_2->last_compile)
		return (coder_1->compiles_left < coder_2->compiles_left);
	return (coder_1->last_compile > coder_2->last_compile);
}

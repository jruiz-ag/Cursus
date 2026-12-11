/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:26:45 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/11 18:43:01 by jruiz-ag         ###   ########.fr       */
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
	int	cont;
	int	*heap;

	cont = 0;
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

int	is_after_edf(int id, int dg, t_organisation *org)
{
	int	to_find;
	int	n_coders;
	long	edf1;
	long	edf2;

	n_coders = org->config->number_of_coders;
	if (dg == id)
		to_find = id - 1;
	else
		to_find = dg;
	to_find = (to_find + n_coders) % n_coders;
	if (org->dongles[dg].heap[0] == id)
		edf1 = 0;
	else
		edf1 = 1;
	if (org->dongles[dg].heap[0] == to_find)
		edf2 = 0;
	else if (org->dongles[dg].heap[1] == to_find)
		edf2 = 1;
	else
		return (0);
	edf1 = org->coders[edf1].last_compile;
	edf2 = org->coders[edf2].last_compile;
	return (edf1 > edf2);
}

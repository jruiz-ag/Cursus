/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithms.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:26:45 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/04 12:45:21 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	ft_fifo(int type, int id, t_organisation *org)
{
	int	cont;
	int	n_coders;

	n_coders = org->config->number_of_coders;
	cont = 0;
	if (type == 0)
	{
		while (cont < (n_coders - 1) && org->heap[cont] != -1)
			++cont;
		org->heap[cont] = id;
		return ;
	}
	while (cont < n_coders)
	{
		if (org->heap[cont] == id)
		{
			while ((org->heap[cont] == id) && (cont < (n_coders - 1)))
			{
				org->heap[cont] = org->heap[cont + 1];
				++cont;
			}
			org->heap[cont] = -1;
		}
		++cont;
	}
}

int	is_after_fifo(int id, int dg, t_organisation *org)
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
	while (cont < org->config->number_of_coders)
	{
		if (org->heap[cont] == to_find)
			return (1);
		else if (org->heap[cont] == id)
			return (0);
		cont++;
	}
	return (0);
}

int	is_after_edf(int id, int dg, t_organisation *org)
{
	int	to_find;
	int	edf1;
	int	edf2;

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

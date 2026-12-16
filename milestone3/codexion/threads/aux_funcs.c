/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aux_funcs.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 02:09:26 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/16 02:11:21 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	actualise(t_organisation *org, int id, int n)
{
	int	d1;
	int	d2;

	idx_dongles(org, id, &d1, &d2);
	org->dongles[d1].last_use = ft_time();
	pthread_mutex_unlock(org->dongles[d1].dongle);
	org->dongles[d1].in_use = 0;
	org->dongles[d2].last_use = ft_time();
	pthread_mutex_unlock(org->dongles[d2].dongle);
	org->dongles[d2].in_use = 0;
	pthread_cond_broadcast(org->dongles[(id + 1) % n].cond);
	pthread_cond_broadcast(org->dongles[(id - 1 + n) % n].cond);
}

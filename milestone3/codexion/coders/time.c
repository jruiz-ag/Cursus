/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 16:48:01 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 16:11:07 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	dongle_wait(t_organisation *org, int id)
{
	pthread_mutex_t	*sensitive;
	pthread_cond_t	*cond;
	int				d1;
	int				d2;
	t_coders		*coder;

	sensitive = org->sensitive;
	cond = org->dongles[id].cond;
	coder = &org->coders[id];
	idx_dongles(org, id, &d1, &d2);
	while (coder->kill == 0 && (!org->coders[id].granted))
		pthread_cond_wait(cond, sensitive);
}

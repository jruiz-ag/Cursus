/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 16:48:01 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/16 01:13:24 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

long	ft_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

struct timespec	ft_set_timeout(long wait_ms)
{
	struct timeval	tv;
	struct timespec	ts;
	long			add_sec;
	long			add_nsec;

	if (wait_ms < 0)
		wait_ms = 0;
	gettimeofday(&tv, NULL);
	add_sec = wait_ms / 1000;
	add_nsec = (wait_ms % 1000) * 1000000;
	ts.tv_sec = tv.tv_sec + add_sec;
	ts.tv_nsec = (tv.tv_usec * 1000) + add_nsec;
	if (ts.tv_nsec >= 1000000000)
	{
		ts.tv_sec += ts.tv_nsec / 1000000000;
		ts.tv_nsec %= 1000000000;
	}
	return (ts);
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

long	higher_timeout(t_organisation *org, int d1, int d2)
{
	long		t1;
	long		t2;
	t_config	*config;

	config = (t_config *)org->config;
	if (org->dongles[d1].last_use == -1 || org->dongles[d2].last_use == -1)
		return (1);
	t1 = org->dongles[d1].last_use + config->dongle_cooldown;
	t2 = org->dongles[d2].last_use + config->dongle_cooldown;
	if (t1 <= 0 || t2 <= 0)
		return (1);
	if (t1 > t2)
		return (t1 - ft_time());
	return (t2 - ft_time());
}

void	dongle_wait(t_organisation *org, int d1, int d2)
{
	pthread_mutex_t	*sensitive;
	pthread_cond_t	*cond;
	struct timespec	ts;
	int				selected;

	selected = -1;
	if (org->dongles[d1].in_use)
		selected = d1;
	else if (org->dongles[d2].in_use)
		selected = d2;
	sensitive = org->sensitive;
	if (selected == -1)
		cond = org->dongles[d1].cond;
	else
		cond = org->dongles[selected].cond;
	if (selected != -1)
		pthread_cond_wait(cond, sensitive);
	else
	{
		ts = ft_set_timeout(higher_timeout(org, d1, d2));
		pthread_cond_timedwait(cond, sensitive, &ts);
	}
}

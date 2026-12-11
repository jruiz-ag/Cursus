/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launch.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:37:40 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/11 18:46:49 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	make_compilation(t_organisation *org, t_coders *coder, int id)
{
	t_config	*config;
	int			d1;
	int			d2;

	config = (t_config *)org->config;
	idx_dongles(org, id, &d1, &d2);
	ft_add(1, id, org, d1);
	ft_add(1, id, org, d2);
	printf("%ld %d is compiling\n", ft_time() - org->ref_time, id + 1);
	coder->last_compile = ft_time();
	pthread_mutex_unlock(org->sensitive);
	usleep((long)config->time_to_compile * 1000);
	pthread_mutex_lock(org->sensitive);
	org->dongles[d1].last_use = ft_time();
	pthread_mutex_unlock(org->dongles[d1].dongle);
	org->dongles[d1].in_use = 0;
	org->dongles[d2].last_use = ft_time();
	pthread_mutex_unlock(org->dongles[d2].dongle);
	org->dongles[d2].in_use = 0;
	if (coder->kill == 1)
		return (-1);
	return (0);
}

static int	make_debugging(t_organisation *org, t_coders *coder, int id)
{
	t_config	*config;

	config = (t_config *)org->config;
	printf("%ld %d is debugging\n", ft_time() - org->ref_time, id + 1);
	pthread_mutex_unlock(org->sensitive);
	usleep((long)config->time_to_debug * 1000);
	pthread_mutex_lock(org->sensitive);
	if (coder->kill == 1)
		return (-1);
	return (0);
}

static void	make_refactoring(t_organisation *org, t_coders *coder, int id)
{
	t_config	*config;

	config = (t_config *)org->config;
	printf("%ld %d is refactoring\n", ft_time() - org->ref_time, id + 1);
	pthread_mutex_unlock(org->sensitive);
	usleep((long)config->time_to_refactor * 1000);
	pthread_mutex_lock(org->sensitive);
	--coder->compiles_left;
	pthread_mutex_unlock(org->sensitive);
}

static void	initialize(void *arg, t_coders **coder,
	t_organisation **org, int *id)
{
	*coder = (t_coders *)arg;
	*org = (t_organisation *)(*coder)->org;
	*id = (*coder)->id;
}

void	*loop(void *arg)
{
	t_coders		*coder;
	t_organisation	*org;
	int				d1;
	int				d2;
	int				id;

	initialize(arg, &coder, &org, &id);
	idx_dongles(org, id, &d1, &d2);
	while (is_alive(coder, org))
	{
		if (take_dongle(org, id, d1, -1) == -1)
			return (NULL);
		if (org->config->number_of_coders == 1)
			return (safe_exit(org, id, d1, -2), NULL);
		if (take_dongle(org, id, d2, d1) == -1)
			return (NULL);
		pthread_mutex_lock(org->sensitive);
		if (make_compilation(org, coder, id) == -1)
			return (safe_exit(org, id, -1, -1), NULL);
		if (make_debugging(org, coder, id) == -1)
			return (safe_exit(org, id, -1, -1), NULL);
		make_refactoring(org, coder, id);
	}
	return (NULL);
}

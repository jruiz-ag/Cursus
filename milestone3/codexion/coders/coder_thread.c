/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_thread.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:37:40 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 18:08:28 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/**
 * @brief Control the compilation stage of a coder.
 * @param org Pointer to the information about thread management.
 * @param coder Pointer to the information of the actual coder.
 * @param id Index to identify the coder.
 * @return 0 in a normal case, -1 when errors take place.
 */
static int	make_compilation(t_organisation *org, t_coders *coder, int id)
{
	int				d1;
	int				d2;
	long			end_time;

	idx_dongles(org, id, &d1, &d2);
	pthread_mutex_lock(org->sensitive);
	if (coder->kill == 1)
		return (safe_exit(org, d1, d2), -1);
	printf("%ld %d is compiling\n", now_ms() - org->ref_time, id + 1);
	coder->last_compile = now_ms();
	end_time = now_ms() + org->config->time_to_compile;
	while ((now_ms() < end_time) && (coder->kill == 0))
	{
		pthread_mutex_unlock(org->sensitive);
		usleep(min(end_time - now_ms(), 5) * 1000);
		pthread_mutex_lock(org->sensitive);
	}
	--coder->compiles_left;
	free_dongles(org, id);
	if (coder->kill == 1)
		return (safe_exit(org, -1, -1), -1);
	return (0);
}

/**
 * @brief Control the debugging stage of a coder.
 * @param org Pointer to the information about thread management.
 * @param coder Pointer to the information of the actual coder.
 * @param id Index to identify the coder.
 * @return 0 in a normal case, -1 when errors take place.
 */
static int	make_debugging(t_organisation *org, t_coders *coder, int id)
{
	long	end_time;

	printf("%ld %d is debugging\n", now_ms() - org->ref_time, id + 1);
	end_time = now_ms() + org->config->time_to_debug;
	while ((now_ms() < end_time) && (coder->kill == 0))
	{
		pthread_mutex_unlock(org->sensitive);
		usleep(min(end_time - now_ms(), 5) * 1000);
		pthread_mutex_lock(org->sensitive);
	}
	if (coder->kill == 1)
		return (-1);
	return (0);
}

/**
 * @brief Control the refactoring stage of a coder.
 * @param org Pointer to the information about thread management.
 * @param coder Pointer to the information of the actual coder.
 * @param id Index to identify the coder.
 */
static void	make_refactoring(t_organisation *org, t_coders *coder, int id)
{
	long	end_time;

	printf("%ld %d is refactoring\n", now_ms() - org->ref_time, id + 1);
	end_time = now_ms() + org->config->time_to_refactor;
	while ((now_ms() < end_time) && (coder->kill == 0))
	{
		pthread_mutex_unlock(org->sensitive);
		usleep(min(end_time - now_ms(), 5) * 1000);
		pthread_mutex_lock(org->sensitive);
	}
	pthread_mutex_unlock(org->sensitive);
}

/**
 * @brief Control the special case when there is only one coder.
 * @param org Pointer to the information about thread management.
 * @param coder Pointer to the information of the actual coder.
 */
static void	unique_coder(t_organisation *org, t_coders *coder)
{
	pthread_mutex_lock(org->sensitive);
	printf("%ld 1 has taken a dongle\n", now_ms() - org->ref_time);
	while (coder->kill != 1)
		dongle_wait(org, 0);
	pthread_mutex_unlock(org->sensitive);
}

void	*thread_loop(void *arg)
{
	t_coders		*coder;
	t_organisation	*org;
	int				d1;
	int				d2;
	int				id;

	coder = (t_coders *)arg;
	org = (t_organisation *)coder->org;
	id = coder->id;
	idx_dongles(org, id, &d1, &d2);
	while (coder_should_continue(org, coder))
	{
		if (((t_config *)org->config)->number_of_coders == 1)
			return (unique_coder(org, coder), NULL);
		if (acquire_dongles(org, id, d1, d2) == -1)
			return (NULL);
		if (make_compilation(org, coder, id) == -1)
			return (NULL);
		if (make_debugging(org, coder, id) == -1)
			return (safe_exit(org, -1, -1), NULL);
		make_refactoring(org, coder, id);
	}
	return (NULL);
}

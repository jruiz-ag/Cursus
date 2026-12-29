/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_thread.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:00:02 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 17:57:52 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/**
 * @brief Send signal when there is a burnout, or when a dongle is set free.
 *	To wake up the slept threads waiting for conditions.
 * @param org Pointer to the information about thread management.
 * @param id Index of the coder that set free his dongles.
 * @param d1 Index of the first dongle to set free.
 * @param d2 Index of the second dongle to set free.
 */
static void	send_signal(t_organisation *org, int id, int d1, int d2)
{
	int	cont;

	if (id == -1)
	{
		cont = 0;
		while (cont < org->config->number_of_coders)
		{
			pthread_cond_broadcast(org->dongles[cont].cond);
			org->coders[cont++].kill = 1;
		}
		return ;
	}
	org->dongles[d1].in_use = 1;
	org->dongles[d2].in_use = 1;
	pop(org, id);
	pthread_cond_broadcast(org->dongles[id].cond);
	org->coders[id].granted = 1;
}

/**
 * @brief Control if any coder have reached its limit to compile or if 
 *	everyone have finished.
 * @param org Pointer to the information about thread management.
 * @param config The parameters that control the execution.
 * @param total Pointer to an integer to measure the amount of finished coders.
 * @param flag Change the status: burnout or finished execution.
 */
static void	check_burnout(t_organisation *org, t_config *config,
							int *total, int *flag)
{
	int			cont;
	t_coders	*coder;

	cont = 0;
	while (cont < config->number_of_coders)
	{
		coder = &org->coders[cont];
		pthread_mutex_lock(org->sensitive);
		if (((now_ms() - coder->last_compile) > config->time_to_burnout)
			&& (coder->compiles_left != 0))
		{
			printf("%ld %d burned out\n", now_ms() - org->ref_time, cont + 1);
			send_signal(org, -1, -1, -1);
			*flag = 1;
			pthread_mutex_unlock(org->sensitive);
			break ;
		}
		if (org->coders[cont].compiles_left == 0)
			(*total)++;
		pthread_mutex_unlock(org->sensitive);
		cont++;
	}
}

/**
 * @brief Dispatch the best requests based on the policy. 
 * @param org Pointer to the information about thread management.
 */
static void	dispatch_requests(t_organisation *org)
{
	int			d1;
	int			d2;
	int			id;
	int			best;
	int			limit;

	best = -1;
	limit = (org->config->time_to_compile + 1) / 2;
	pthread_mutex_lock(org->sensitive);
	id = find_best(org, best);
	if (org->first_wave && (now_ms() - org->ref_time) >= limit)
		org->first_wave = 0;
	while (id != -1)
	{
		idx_dongles(org, id, &d1, &d2);
		send_signal(org, id, d1, d2);
		id = find_best(org, best);
	}
	pthread_mutex_unlock(org->sensitive);
}

/**
 * @brief The monitor thread keep control the requests of dongles and burnouts.
 * @param org Pointer to the information about thread management.
 * @param config The parameters that control the execution.
 */
static void	monitor_loop(t_organisation *org, t_config *config)
{
	int	i;
	int	flag;
	int	total;

	flag = 0;
	while (flag == 0)
	{
		total = 0;
		check_burnout(org, config, &total, &flag);
		if (total == config->number_of_coders)
		{
			i = 0;
			pthread_mutex_lock(org->sensitive);
			while (i < config->number_of_coders)
				org->coders[i++].kill = 1;
			pthread_mutex_unlock(org->sensitive);
			flag = 1;
		}
		if (flag == 0)
			dispatch_requests(org);
		usleep(100);
	}
}

void	launch(t_organisation *organisation, t_config *config)
{
	int	cont;

	pthread_mutex_lock(organisation->sensitive);
	cont = 0;
	while (cont < config->number_of_coders)
	{
		pthread_create(organisation->coders[cont].coder, NULL,
			&thread_loop, &organisation->coders[cont]);
		++cont;
	}
	organisation->ref_time = now_ms();
	cont = 0;
	while (cont < config->number_of_coders)
		organisation->coders[cont++].last_compile = now_ms();
	pthread_mutex_unlock(organisation->sensitive);
	monitor_loop(organisation, config);
	cont = 0;
	while (cont < config->number_of_coders)
		pthread_join(organisation->coders[cont++].coder[0], NULL);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_thread.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:00:02 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/16 14:19:04 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	send_signal(t_organisation org, t_config *config)
{
	int	cont;

	cont = 0;
	while (cont < config->number_of_coders)
	{
		pthread_cond_broadcast(org.dongles[cont].cond);
		org.coders[cont++].kill = 1;
	}
}

/**
 * @brief Revise if any coder has reached its possible limit to compile.
 * @param organisation All of the coders and dongles info.
 * @param config Pointer to all the configuration about times and cooldown.
 * @param total Pointer to measure the amount of coders who have finished.
 * @param flag Pointer to control if any thread have burned out.
 */
static void	revision_burnout(t_organisation org, t_config *config,
							int *total, int *flag)
{
	int			cont;
	t_coders	*coder;

	cont = 0;
	while (cont < config->number_of_coders)
	{
		coder = &org.coders[cont];
		pthread_mutex_lock(org.sensitive);
		if (((ft_time() - coder->last_compile) > config->time_to_burnout)
			&& (coder->compiles_left != 0))
		{
			printf("%ld %d burned out\n", ft_time() - org.ref_time, cont + 1);
			send_signal(org, config);
			*flag = 1;
			pthread_mutex_unlock(org.sensitive);
			break ;
		}
		if (org.coders[cont].compiles_left == 0)
			(*total)++;
		pthread_mutex_unlock(org.sensitive);
		cont++;
	}
}

static void	revision_cooldowns(t_organisation *org)
{
	int			cont;
	int			cooldown;
	long		last_ref;
	int			n;

	n = ((t_config *)org->config)->number_of_coders;
	cooldown = ((t_config *)org->config)->dongle_cooldown;
	cont = 0;
	while (cont < n)
	{
		pthread_mutex_lock(org->sensitive);
		last_ref = org->dongles[cont].last_use;
		if (!(org->dongles[cont].in_use))
		{
			if ((last_ref != -1) && (last_ref + cooldown) < ft_time())
			{
				pthread_cond_broadcast(org->dongles[cont].cond);
				pthread_cond_broadcast(org->dongles[(cont - 1 + n) % n].cond);
				org->dongles[cont].last_use = -1;
			}
		}
		pthread_mutex_unlock(org->sensitive);
		cont++;
	}
}

/**
 * @brief The monitor thread keep controlling when the execution finish.
 * @param organisation All of the coders and dongles info.
 * @param config Pointer to all the configuration about times and cooldown.
 */
static void	control_burnout(t_organisation *org, t_config *config)
{
	int	i;
	int	flag;
	int	total;

	flag = 0;
	while (flag == 0)
	{
		usleep(500);
		total = 0;
		revision_cooldowns(org);
		revision_burnout(*org, config, &total, &flag);
		if (total == config->number_of_coders)
		{
			i = 0;
			pthread_mutex_lock(org->sensitive);
			while (i < config->number_of_coders)
				org->coders[i++].kill = 1;
			pthread_mutex_unlock(org->sensitive);
			flag = 1;
		}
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
			&loop, &organisation->coders[cont]);
		++cont;
	}
	organisation->ref_time = ft_time();
	cont = 0;
	while (cont < config->number_of_coders)
		organisation->coders[cont++].last_compile = ft_time();
	pthread_mutex_unlock(organisation->sensitive);
	control_burnout(organisation, config);
	cont = 0;
	while (cont < config->number_of_coders)
		pthread_join(organisation->coders[cont++].coder[0], NULL);
}

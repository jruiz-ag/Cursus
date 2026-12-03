/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allocation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:42:20 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/03 19:13:22 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	*gen_heap(t_config *config)
{
	int	*heap;
	int	cont;

	heap = malloc(config->number_of_coders * sizeof(int));
	if (!heap)
		return (NULL);
	cont = 0;
	while (cont < config->number_of_coders)
		heap[cont++] = -1;
	return (heap);
}

/**
 * @brief Control that the whole needed data can be allocated.
 * @param creation Useful to allocate the info.
 * @param config Necessary info to control the generation.
 * @return 0 if everything is okey, -1 in case of errors.
 */
int	ft_alloc_in_memory(t_allocator *alloc, t_config *conf)
{
	alloc->info_coders = malloc(sizeof(t_coders) * conf->number_of_coders);
	alloc->info_dongles = malloc(sizeof(t_dongles) * conf->number_of_coders);
	alloc->coders = malloc(sizeof(pthread_t) * conf->number_of_coders);
	alloc->dongles = malloc(sizeof(pthread_mutex_t) * conf->number_of_coders);
	alloc->cond = malloc(sizeof(pthread_cond_t) * conf->number_of_coders);
	alloc->sensitive = malloc(sizeof(pthread_mutex_t));
	if (!(alloc->info_coders && alloc->info_dongles && alloc->coders
			&& alloc->dongles && alloc->cond && alloc->sensitive))
	{
		ft_clear(alloc);
		return (-1);
	}
	return (0);
}

int	ft_creation(t_organisation *org, t_config config)
{
	t_allocator		creation;
	t_coders		*aux_c;
	int				cont;

	if (ft_alloc_in_memory(&creation, &config) == -1)
		return (-1);
	cont = 0;
	while (cont < config.number_of_coders)
	{
		aux_c = &creation.info_coders[cont];
		aux_c->coder = &creation.coders[cont];
		aux_c->compiles_left = config.number_of_compiles_required;
		aux_c->id = cont;
		aux_c->kill = 0;
		pthread_mutex_init(&creation.dongles[cont], NULL);
		pthread_cond_init(&creation.cond[cont], NULL);
		creation.info_dongles[cont].dongle = &creation.dongles[cont];
		creation.info_dongles[cont].cond = &creation.cond[cont];
		creation.info_dongles[cont++].in_use = 0;
	}
	pthread_mutex_init(creation.sensitive, NULL);
	*org = (t_organisation){creation.info_coders, creation.info_dongles,
		NULL, 0, creation.sensitive, NULL};
	return (0);
}

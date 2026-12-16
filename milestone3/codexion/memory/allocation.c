/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allocation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:42:20 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/16 02:27:26 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

/**
 * @brief Create a heap in order for the fifo management.
 * @param config The parameters that control the amount of possible coders.
 * @return A list with all of the values as -1.
 */
static int	*gen_heap(t_config *config)
{
	int	*heap;
	int	cont;

	heap = malloc(config->number_of_coders * sizeof(int) * 2);
	if (!heap)
		return (NULL);
	cont = 0;
	while (cont < (config->number_of_coders * 2))
		heap[cont++] = -1;
	return (heap);
}

/**
 * @brief Validate if all data could have been allocated.
 * @param alloc structure with the whole data allocate in memory.
 * @return 1 if everything is okey, 0 in other case.
 */
static int	valid_alloc(t_allocator *alloc)
{
	if (!(alloc->info_coders && alloc->info_dongles))
		return (0);
	if (!(alloc->coders && alloc->dongles))
		return (0);
	if (!(alloc->cond && alloc->sensitive && alloc->timeout))
		return (0);
	return (1);
}

/**
 * @brief Control that the whole needed data can be allocated.
 * @param creation Useful to allocate the info.
 * @param config Necessary info to control the generation.
 * @return 0 if everything is okey, -1 in case of errors.
 */
static int	ft_alloc_in_memory(t_allocator *alloc, t_config conf)
{
	alloc->info_coders = malloc(sizeof(t_coders) * conf.number_of_coders);
	alloc->info_dongles = malloc(sizeof(t_dongles) * conf.number_of_coders);
	alloc->coders = malloc(sizeof(pthread_t) * conf.number_of_coders);
	alloc->dongles = malloc(sizeof(pthread_mutex_t) * conf.number_of_coders);
	alloc->cond = malloc(sizeof(pthread_cond_t) * conf.number_of_coders);
	alloc->sensitive = malloc(sizeof(pthread_mutex_t));
	alloc->config = conf;
	alloc->timeout = malloc(sizeof(pthread_cond_t));
	if (!(valid_alloc(alloc)))
		return (ft_clear(alloc));
	return (0);
}

/**
 * @brief Control that the whole needed data can be allocated.
 * @param creation Useful to allocate the info.
 * @param config Necessary info to control the generation.
 * @return 0 if everything is okey, -1 in case of errors.
 */
static void	ft_assign(t_allocator *creation, t_config *config, int *cont)
{
	t_coders	*coder;
	t_dongles	*dongle;

	*cont = 0;
	while (*cont < config->number_of_coders)
	{
		coder = &creation->info_coders[*cont];
		dongle = &creation->info_dongles[*cont];
		pthread_mutex_init(&creation->dongles[*cont], NULL);
		pthread_cond_init(&creation->cond[*cont], NULL);
		coder->coder = &creation->coders[*cont];
		coder->id = *cont;
		coder->kill = 0;
		coder->compiles_left = creation->config.number_of_compiles_required;
		dongle->last_use = -1;
		dongle->in_use = 0;
		dongle->dongle = &creation->dongles[*cont];
		dongle->cond = &creation->cond[*cont];
		++*cont;
	}
	pthread_mutex_init(creation->sensitive, NULL);
	pthread_cond_init(creation->timeout, NULL);
	*cont = 0;
}

int	ft_creation(t_organisation *org, t_config *config)
{
	t_allocator		creation;
	int				cont;
	int				*heaps;

	if (ft_alloc_in_memory(&creation, *config) == -1)
		return (-1);
	ft_assign(&creation, config, &cont);
	*org = (t_organisation){creation.info_coders, creation.info_dongles,
		config, 0, creation.sensitive, creation.timeout};
	while (cont < config->number_of_coders)
	{
		org->coders[cont].org = (void *)org;
		org->coders[cont].config = (void *)config;
		cont++;
	}
	cont = 0;
	heaps = gen_heap(config);
	if (!heaps)
		return (-2);
	while (cont < config->number_of_coders)
	{
		org->dongles[cont].heap = &heaps[cont * 2];
		++cont;
	}
	return (0);
}

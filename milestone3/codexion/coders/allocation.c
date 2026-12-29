/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allocation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:42:20 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 16:55:59 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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
	if (!(alloc->cond && alloc->sensitive))
		return (0);
	return (1);
}

/**
 * @brief Control that the whole needed data can be allocated.
 * @param alloc Useful to allocate the info.
 * @param config Necessary info to control the generation.
 * @return 0 if everything is okey, -1 in case of errors.
 */
static int	alloc_in_memory(t_allocator *alloc, t_config config)
{
	alloc->info_coders = malloc(sizeof(t_coders) * config.number_of_coders);
	alloc->info_dongles = malloc(sizeof(t_dongles) * config.number_of_coders);
	alloc->coders = malloc(sizeof(pthread_t) * config.number_of_coders);
	alloc->dongles = malloc(sizeof(pthread_mutex_t) * config.number_of_coders);
	alloc->cond = malloc(sizeof(pthread_cond_t) * config.number_of_coders);
	alloc->sensitive = malloc(sizeof(pthread_mutex_t));
	alloc->config = config;
	if (!(valid_alloc(alloc)))
		return (clear(alloc));
	return (0);
}

/**
 * @brief Assign the data that was allocated in memory to our useful structure.
 * @param creation Structure which control the allocation in memory.
 * @param config Necessary info to control the generation.
 */
static void	assign(t_allocator *creation, t_config *config)
{
	t_coders	*coder;
	t_dongles	*dongle;
	int			cont;

	cont = 0;
	while (cont < config->number_of_coders)
	{
		coder = &creation->info_coders[cont];
		dongle = &creation->info_dongles[cont];
		pthread_mutex_init(&creation->dongles[cont], NULL);
		pthread_cond_init(&creation->cond[cont], NULL);
		coder->coder = &creation->coders[cont];
		coder->id = cont;
		coder->kill = 0;
		coder->granted = 0;
		coder->compiles_left = creation->config.number_of_compiles_required;
		dongle->last_use = -1;
		dongle->in_use = 0;
		dongle->dongle = &creation->dongles[cont];
		dongle->cond = &creation->cond[cont];
		++cont;
	}
	pthread_mutex_init(creation->sensitive, NULL);
}

/**
 * @brief Allocate the whole space in memory required by the requests-heap. 
 * @param org Pointer to the information about thread management.
 */
static void	build_heap(t_organisation *org)
{
	t_request	*requests;
	t_queue		*queue;
	int			cont;

	queue = org->queue;
	requests = malloc(org->config->number_of_coders * sizeof(t_request));
	if (!requests)
	{
		queue[0].items = NULL;
		return ;
	}
	cont = 0;
	while (cont < org->config->number_of_coders)
	{
		requests[cont].coder_id = -1;
		requests[cont].sequence = -1;
		requests[cont].deadline = -1;
		++cont;
	}
	queue[0].items = requests;
	queue[0].size = 0;
}

int	creation(t_organisation *org, t_config *config, t_queue *queue)
{
	t_allocator		creation;
	int				cont;

	if (alloc_in_memory(&creation, *config) == -1)
		return (-1);
	assign(&creation, config);
	*org = (t_organisation){creation.info_coders, creation.info_dongles,
		config, 0, creation.sensitive, queue, 0, 1};
	cont = 0;
	while (cont < config->number_of_coders)
	{
		org->coders[cont].org = (void *)org;
		org->coders[cont].config = (void *)config;
		cont++;
	}
	build_heap(org);
	if (!org->queue->items)
		return (-2);
	return (0);
}

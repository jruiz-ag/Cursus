/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allocation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:42:20 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/10 20:41:11 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

/**
 * @brief Create a heap in order for the fifo management.
 * @param config The parameters that control the amount of possible coders.
 * @return A list with all of the values as -1.
 */
static int	*gen_heap(t_config config)
{
	int	*heap;
	int	cont;

	heap = malloc(config.number_of_coders * sizeof(int));
	if (!heap)
		return (NULL);
	cont = 0;
	while (cont < config.number_of_coders)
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
	if (!(alloc->cond && alloc->sensitive))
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
static void	ft_assign(t_coders *info_coder, t_dongles *info_dongle,
				t_allocator creation, int cont)
{
	pthread_mutex_init(&creation.dongles[cont], NULL);
	pthread_cond_init(&creation.cond[cont], NULL);
	info_coder->coder = &creation.coders[cont];
	info_coder->id = cont;
	info_coder->kill = 0;
	info_coder->compiles_left = creation.config.number_of_compiles_required;
	info_dongle->last_use = -1;
	info_dongle->in_use = 0;
	info_dongle->dongle = &creation.dongles[cont];
	info_dongle->cond = &creation.cond[cont];
}

int	ft_creation(t_organisation *org, t_config *config)
{
	t_allocator		creation;
	int				cont;

	if (ft_alloc_in_memory(&creation, *config) == -1)
		return (-1);
	cont = 0;
	while (cont < config->number_of_coders)
	{
		ft_assign(&creation.info_coders[cont], &creation.info_dongles[cont],
			creation, cont);
		cont++;
	}
	pthread_mutex_init(creation.sensitive, NULL);
	*org = (t_organisation){creation.info_coders, creation.info_dongles,
		config, 0, creation.sensitive, gen_heap(*config)};
	cont = 0;
	while (cont < config->number_of_coders)
	{
		org->coders[cont].org = (void *)org;
		org->coders[cont].config = (void *)config;
		cont++;
	}
	if (!org->heap)
		return (-2);
	return (0);
}

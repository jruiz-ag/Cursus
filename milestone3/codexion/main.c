/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:20:45 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/03 14:32:21 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"
/*
static void	ft_show_config(t_config *config)
{
	printf("number_of_coders: %d\n", config->number_of_coders);
	printf("time_to_burnout: %d\n", config->time_to_burnout);
	printf("time_to_compile: %d\n", config->time_to_compile);
	printf("time_to_debug: %d\n", config->time_to_debug);
	printf("time_to_refactor: %d\n", config->time_to_refactor);
	printf("compiles_required: %d\n", config->number_of_compiles_required);
	printf("dongle_cooldown: %d\n", config->dongle_cooldown);
	printf("scheduler: %d\n", config->scheduler);
}
*/

static t_organisation	ft_creation(t_config *config)
{
	int				cont;
	pthread_t		*coders;
	pthread_mutex_t	*dongles;
	pthread_cond_t	*cond;
	pthread_mutex_t *sensitive;
	t_coders		*info_coders;
	t_dongles		*info_dongles;
	t_coders		*aux_c;

	cont = 0;
	info_coders = malloc(sizeof(t_coders) * config->number_of_coders);
	info_dongles = malloc(sizeof(t_dongles) * config->number_of_coders);
	coders = malloc(sizeof(pthread_t) * config->number_of_coders);
	dongles = malloc(sizeof(pthread_mutex_t) * config->number_of_coders);
	cond = malloc(sizeof(pthread_cond_t) * config->number_of_coders);
	sensitive = malloc(sizeof(pthread_mutex_t));
	while (cont < config->number_of_coders)
	{
		aux_c = &info_coders[cont];
		aux_c->coder = &coders[cont];
		aux_c->compiles_left = config->number_of_compiles_required;
		aux_c->id = cont;
		aux_c->kill = 0;
		pthread_mutex_init(&dongles[cont], NULL);
		pthread_cond_init(&cond[cont], NULL);
		info_dongles[cont].dongle = &dongles[cont];
		info_dongles[cont].cond = &cond[cont];
		info_dongles[cont++].in_use = 0;
	}
	pthread_mutex_init(sensitive, NULL);
	return ((t_organisation){info_coders, info_dongles, NULL, 0, sensitive, NULL});
}

int			*gen_fifo(t_config *config)
{
	int	*heap;
	int	cont;

	heap = malloc(config->number_of_coders * sizeof(int));
	cont = 0;
	while(cont < config->number_of_coders)
		heap[cont++] = -1;
	return (heap);
}

static void	ft_modify(t_organisation *organisation, t_config *config)
{
	int	cont;

	cont = 0;
	while(cont < config->number_of_coders)
	{
		organisation->coders[cont].org = (void *)organisation;
		organisation->coders[cont].config = (void *)config;
		++cont;
	}
	organisation->heap = gen_fifo(config);
	organisation->config = config;
}

static void	ft_free(t_organisation organisation, t_config *config)
{
	int	cont;

	cont = 0;
	while(cont < config->number_of_coders)
	{
		pthread_mutex_destroy(organisation.dongles[cont].dongle);
		pthread_cond_destroy(organisation.dongles[cont].cond);
		++cont;
	}
	pthread_mutex_destroy(organisation.sensitive);
	free(organisation.sensitive);
	free(organisation.heap);
	free(organisation.coders[0].coder);
	free(organisation.coders);
	free(organisation.dongles[0].dongle);
	free(organisation.dongles[0].cond);
	free(organisation.dongles);
}

int		main(int argc, char **argv)
{
	t_config		*config;
	t_organisation	organisation;

	if (argc != 9)
		return (ft_error(0));
	config = ft_parser(argv);
	if (!config)
		return (ft_error(1));
	organisation = ft_creation(config);
	ft_modify(&organisation, config);
	launch(&organisation, config);
	ft_free(organisation, config);
	//ft_show_config(config);
	free(config);
}

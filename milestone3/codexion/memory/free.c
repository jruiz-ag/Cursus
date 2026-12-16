/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:39:38 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/16 02:27:13 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	ft_free(t_organisation *organisation, t_config *config)
{
	int	cont;

	cont = 0;
	while (cont < config->number_of_coders)
	{
		pthread_mutex_destroy(organisation->dongles[cont].dongle);
		pthread_cond_destroy(organisation->dongles[cont++].cond);
	}
	pthread_mutex_destroy(organisation->sensitive);
	pthread_cond_destroy(organisation->timeout);
	free(organisation->sensitive);
	free(organisation->timeout);
	free(organisation->coders[0].coder);
	free(organisation->coders);
	free(organisation->dongles[0].dongle);
	free(organisation->dongles[0].cond);
	free(organisation->dongles[0].heap);
	free(organisation->dongles);
}

int	ft_clear(t_allocator *to_clean)
{
	if (to_clean->info_coders)
		free(to_clean->info_coders);
	if (to_clean->info_dongles)
		free(to_clean->info_dongles);
	if (to_clean->coders)
		free(to_clean->coders);
	if (to_clean->dongles)
		free(to_clean->dongles);
	if (to_clean->sensitive)
		free(to_clean->sensitive);
	if (to_clean->cond)
		free(to_clean->cond);
	if (to_clean->timeout)
		free(to_clean->timeout);
	return (-1);
}

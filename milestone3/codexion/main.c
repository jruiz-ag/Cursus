/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:20:45 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/03 19:32:21 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	ft_modify(t_organisation *organisation, t_config *config)
{
	int	cont;

	cont = 0;
	while (cont < config->number_of_coders)
	{
		organisation->coders[cont].org = (void *)organisation;
		organisation->coders[cont].config = (void *)config;
		++cont;
	}
	organisation->heap = gen_heap(config);
	if (!organisation->heap)
		return (-1);
	organisation->config = config;
	return (0);
}

int	main(int argc, char **argv)
{
	t_config		config;
	t_organisation	organisation;

	if (argc != 9)
		return (ft_error(0));
	if (ft_parser(argv, &config) == -1)
		return (ft_error(1));
	if (ft_creation(&organisation, config) == -1)
		return (ft_error(2));
	if (ft_modify(&organisation, &config) == -1)
		return (ft_free(&organisation, &config), (ft_error(2)));
	launch(&organisation, &config);
	ft_free(&organisation, &config);
	return (0);
}

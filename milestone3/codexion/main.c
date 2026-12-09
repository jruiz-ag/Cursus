/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:20:45 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/04 12:25:24 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config		config;
	t_organisation	organisation;
	int				error;

	if (argc != 9)
		return (ft_error(0));
	if (ft_parser(argv, &config) == -1)
		return (ft_error(1));
	error = ft_creation(&organisation, &config);
	if (error == -1)
		return (ft_error(2));
	if (error == -2)
		return (ft_free(&organisation, &config), (ft_error(2)));
	launch(&organisation, &config);
	ft_free(&organisation, &config);
	return (0);
}

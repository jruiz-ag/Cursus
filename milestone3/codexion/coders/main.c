/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:20:45 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 16:16:55 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config		config;
	t_organisation	organisation;
	t_queue			queue;
	int				error;

	if (argc != 9)
		return (show_error(0));
	if (parser(argv, &config) == -1)
		return (show_error(1));
	error = creation(&organisation, &config, &queue);
	if (error == -1)
		return (show_error(2));
	if (error == -2)
		return (free_org(&organisation, &config), (show_error(2)));
	launch(&organisation, &config);
	free_org(&organisation, &config);
	return (0);
}

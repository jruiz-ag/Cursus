/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 16:12:11 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/11/20 16:29:14 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_error(int type)
{
	if (type == 1)
	{
		printf("Invalid values given");
		return (-1);
	}
	printf("Error the input must be: ./codexion <number_of_coders> ");
	printf("<time_to_burnout> <time_to_compile> <time_to_debug> ");
	printf("<time_to_refactor> <number_of_compiles_required> ");
	printf("<dongle_cooldown> <scheduler>");
	return (-1);
}
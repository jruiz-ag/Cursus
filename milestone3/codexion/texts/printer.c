/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:14:39 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/03 19:31:26 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

void	printer(pthread_mutex_t *sensitive, int type, int id, int ms)
{
	pthread_mutex_lock(sensitive);
	printf("%d %d ", ms, id);
	if (type == 0)
		printf("has taken a dongle");
	else if (type == 1)
		printf("is compiling");
	else if (type == 2)
		printf("is debugging");
	else if (type == 3)
		printf("is refactoring");
	printf("\n");
	pthread_mutex_unlock(sensitive);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 16:48:01 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/04 13:17:07 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

int	ft_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

struct timespec	ft_set_timeout(int wait_ms)
{
	struct timeval	tv;
	struct timespec	ts;
	long			add_sec;
	long			add_nsec;

	if (wait_ms < 0)
		wait_ms = 0;
	gettimeofday(&tv, NULL);
	add_sec = wait_ms / 1000;
	add_nsec = (wait_ms % 1000) * 1000000;
	ts.tv_sec = tv.tv_sec + add_sec;
	ts.tv_nsec = (tv.tv_usec * 1000) + add_nsec;
	if (ts.tv_nsec >= 1000000000)
	{
		ts.tv_sec += ts.tv_nsec / 1000000000;
		ts.tv_nsec %= 1000000000;
	}
	return (ts);
}

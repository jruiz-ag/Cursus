/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:41:36 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/03 14:33:22 by jruiz-ag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>

/**
 * @struct e_config
 * @brief Contains the configuration who control the whole project.
*/
typedef struct e_config
{
	int	number_of_coders;
	int	time_to_burnout;
	int	time_to_compile;
	int	time_to_debug;
	int	time_to_refactor;
	int	number_of_compiles_required;
	int	dongle_cooldown;
	int	scheduler;
}	t_config;

/**
 * @struct e_coders
 * @brief Contains the whole info about a coder.
*/
typedef struct e_coders
{
	pthread_t		*coder;
	int				compiles_left;
	int				last_compile;
	int				id;
	void			*org;
	void			*config;
	int				kill;
}	t_coders;

/**
 * @struct e_dongles
 * @brief Contains the whole info about a dongle.
*/
typedef struct e_dongles
{
	pthread_mutex_t	*dongle;
	pthread_cond_t	*cond;
	int				last_use;
	int				in_use;
}	t_dongles;

/**
 * @struct e_organization
 * @brief Contains the pointers to the coders and dongles to work.
*/
typedef struct e_organization
{
	t_coders		*coders;
	t_dongles		*dongles;
	t_config		*config;
	int				ref_time;
	pthread_mutex_t *sensitive;
	int				*heap;
}	t_organisation;


/**
 * @brief Control if the input values are valid.
 * @param argv Pointer to the strings of argv.
 * @return pointer to struct t_config with the wholes parameters validated.
 */
t_config	*ft_parser(char **argv);

/**
 * @brief Show an error in a conflict situation.
 * @param type Which type of case took place to show different errors.
 * @return 1 cause is an invalid situation.
 */
int	ft_error(int type);

/**
 * @brief Calculates the amount of miliseconds from creation of Unix.
 * @return An integer which act as miliseconds.
 */
int	ft_time(void);

/**
 * @brief Launch each thread to perform its loop.
 * @param organisation All of the coders and dongles info.
 * @param config All the configuration about times and cooldown.
 */
void	launch(t_organisation *organisation, t_config *config);

struct timespec	ft_set_timeout(int wait_ms);

#endif
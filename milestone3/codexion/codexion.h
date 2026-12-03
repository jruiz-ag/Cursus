/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:41:36 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/03 19:34:20 by jruiz-ag         ###   ########.fr       */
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
	pthread_mutex_t	*sensitive;
	int				*heap;
}	t_organisation;

/**
 * @struct e_allocator
 * @brief Contains the info during the allocation of memory.
*/
typedef struct e_allocator
{
	t_coders		*info_coders;
	t_dongles		*info_dongles;
	pthread_t		*coders;
	pthread_mutex_t	*dongles;
	pthread_cond_t	*cond;
	pthread_mutex_t	*sensitive;
}	t_allocator;

/**
 * @brief Control if the input is the valid and it can be safed.
 * @param argv Pointer to the strings of argv.
 * @param config Pointer where is going to be safed all of the info. 
 */
int				ft_parser(char **argv, t_config *config);

/**
 * @brief Show an error in a conflict situation.
 * @param type Which type of case took place to show different errors.
 * @return 1 cause is an invalid situation.
 */
int				ft_error(int type);

/**
 * @brief Calculates the amount of miliseconds from creation of Unix.
 * @return An integer which act as miliseconds.
 */
int				ft_time(void);

/**
 * @brief Launch each thread to perform its loop.
 * @param organisation All of the coders and dongles info.
 * @param config All the configuration about times and cooldown.
 */
void			launch(t_organisation *organisation, t_config *config);

/**
 * @brief Calculates a structure of time to set a timeout.
 * @param wait_ms How many ms is going to be stablished a timeout.
 * @return struct timespect with the limit of the timeout.
 */
struct timespec	ft_set_timeout(int wait_ms);

/**
 * @brief Correctly freed all of the allocated memory.
 * @param organisation Pointer to the information about thread management.
 * @param config The parameters that control the execution.
 */
void			ft_free(t_organisation *organisation, t_config *config);

/**
 * @brief Free allocated memory in the middle of a failed allocation.
 * @param to_clean structure with the whole info to correctly freed.
 */
void			ft_clear(t_allocator *to_clean);

/**
 * @brief Create a heap in order for the fifo management.
 * @param config The parameters that control the amount of possible coders.
 * @return A list with all of the values as -1.
 */
int				*gen_heap(t_config *config);

/**
 * @brief Create the whole organisation for thread management.
 * @param config The parameters that control the amount of possible coders.
 * @param org The pointer to overwrite the whole information for the control.
 * @return 0 if all is perfect, 1 in case of errors.
 */
int				ft_creation(t_organisation *org, t_config config);

/**
 * @brief Print any of the typical cases in a control way with a mutex.
 * @param sensitive Mutex to only print one at each time.
 * @param type Which case of operation is going to be operated.
 * @param ms In which timestamp the action is performed.
 */
void			printer(pthread_mutex_t *sensitive, int type, int id, int ms);

#endif
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jruiz-ag <jruiz-ag@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:41:36 by jruiz-ag          #+#    #+#             */
/*   Updated: 2026/12/29 17:11:42 by jruiz-ag         ###   ########.fr       */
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
 * @struct s_config
 * @brief Contains the configuration who control the whole project.
*/
typedef struct s_config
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
 * @struct s_coders
 * @brief Contains the whole info about a coder.
*/
typedef struct s_coders
{
	pthread_t		*coder;
	int				compiles_left;
	long			last_compile;
	int				id;
	void			*org;
	void			*config;
	int				kill;
	int				granted;
}	t_coders;

/**
 * @struct s_request
 * @brief Contains a request for a dongle.
*/
typedef struct s_request
{
	int				coder_id;
	long			sequence;
	long			deadline;
}	t_request;

/**
 * @struct s_queue
 * @brief Contains the total requests for dongles.
*/
typedef struct s_queue
{
	t_request	*items;
	int			size;
}	t_queue;

/**
 * @struct s_dongles
 * @brief Contains the whole info about a dongle.
*/
typedef struct s_dongles
{
	pthread_mutex_t	*dongle;
	long			last_use;
	int				in_use;
	t_queue			queue;
	pthread_cond_t	*cond;
}	t_dongles;

/**
 * @struct s_organization
 * @brief Contains the whole info about coders, dongles and configuration.
*/
typedef struct s_organization
{
	t_coders		*coders;
	t_dongles		*dongles;
	t_config		*config;
	long			ref_time;
	pthread_mutex_t	*sensitive;
	t_queue			*queue;
	long			next_sequence;
	int				first_wave;
}	t_organisation;

/**
 * @struct s_allocator
 * @brief Contains the info during the allocation of memory.
*/
typedef struct s_allocator
{
	t_coders		*info_coders;
	t_dongles		*info_dongles;
	pthread_t		*coders;
	pthread_mutex_t	*dongles;
	pthread_cond_t	*cond;
	pthread_mutex_t	*sensitive;
	pthread_cond_t	*timeout;
	t_config		config;
}	t_allocator;

/**
 * @brief Control if the input is valid and if it can be saved in memory.
 * @param argv Pointer to the strings of argv.
 * @param config Pointer where is going to be saved all of the info. 
 * @return 0 if all is correct, -1 in the case of an invalid situation.
 */
int		parser(char **argv, t_config *config);

/**
 * @brief Show an error in a conflict situation.
 * @param type Which type of case took place to show different errors.
 * @return -1 cause is an invalid situation.
 */
int		show_error(int type);

/**
 * @brief Calculates the amount of miliseconds from creation of Unix.
 * @return A long number which act as miliseconds.
 */
long	now_ms(void);

/**
 * @brief Launch each thread to perform its loop.
 * @param organisation Pointer to the information about thread management.
 * @param config The parameters that control the execution.
 */
void	launch(t_organisation *organisation, t_config *config);

/**
 * @brief Correctly freed all of the allocated memory.
 * @param organisation Pointer to the information about thread management.
 * @param config The parameters that control the execution.
 */
void	free_org(t_organisation *organisation, t_config *config);

/**
 * @brief Free allocated memory in the middle of a failed allocation.
 * @param to_clean structure with the whole info to correctly free it.
 * @return -1 because of being an error.
 */
int		clear(t_allocator *to_clean);

/**
 * @brief Create the whole organisation for thread management.
 * @param config The parameters that control the amount of possible coders.
 * @param org The pointer to overwrite the whole information for the control.
 * @param queue The priority queue.
 * @return 0 if all is perfect, -1/-2 in case of different errors.
 */
int		creation(t_organisation *org, t_config *config, t_queue *queue);

/**
 * @brief Perform the activity of each thread.
 * @param arg An anonymous pointer with the whole info of the coder.
 */
void	*thread_loop(void *arg);

/**
 * @brief Extract the index of dongles associated with a coder. 
 * @param org Pointer to the information about thread management.
 * @param id Number to identify the affected coder.
 * @param d1 Pointer to save the index of the first dongle.
 * @param d2 Pointer to save the index of the second dongle.
 */
void	idx_dongles( t_organisation *org, int id, int *d1, int *d2);

/**
 * @brief Unlock mutex and control freedom of dongles when finish is reached.
 * @param org Pointer to the information about thread management.
 * @param d1 Index of the first dongle controlled by the coder.
 * @param d2 Index of the second dongle controlled by the coder.
 */
int		safe_exit(t_organisation *org, int d1, int d2);

/**
 * @brief Request the dongles associated to the coder who want to compile. 
 * @param org Pointer to the information about thread management.
 * @param id Number to identify the affected coder.
 * @param d1 Index of the first dongle which the coder request.
 * @param d2 Index of the second dongle which the coder request.
 */
int		acquire_dongles(t_organisation *org, int id, int d1, int d2);

/**
 * @brief Evaluate if the coder is alive and has more compiles left.
 * @param org Pointer to the information about thread management.
 * @param coder Pointer to the coder who is evaluated.
 */
int		coder_should_continue(t_organisation *org, t_coders *coder);

/**
 * @brief Send a coder to sleep waiting for the freedom of his dongles.
 * @param organisation Pointer to the information about thread management.
 * @param id Index of the coder who request its dongles.
 */
void	dongle_wait(t_organisation *org, int id);

/**
 * @brief Unlock the dongles and free them so others can use them.
 * @param org Pointer to the information about thread management.
 * @param id Index of the coder who set free its dongles.
 */
void	free_dongles(t_organisation *org, int id);

/**
 * @brief Add the request of a coder to the min-heap.
 * @param org Pointer to the information about thread management.
 * @param id Index of the coder who make the request.
 */
void	push(t_organisation *org, int id);

/**
 * @brief Remove the request of a coder from the min-heap.
 * @param org Pointer to the information about thread management.
 * @param id Index of the coder who have solved his request.
 */
void	pop(t_organisation *org, int id);

/**
 * @brief Find the best request in the heap based on the policy edf/fifo.
 * @param org Pointer to the information about thread management.
 * @param best Auxiliar integer to measure the best requested metric.
 */
int		find_best(t_organisation *org, int best);

/**
 * @brief Swap to requests to order the min-heap.
 * @param r1 Pointer with the info of the second request.
 * @param r2 Pointer with the info of the first request.
 */
void	swap_requests(t_request *r1, t_request *r2);

/**
 * @brief Find the minimum among two values.
 * @param n1 First number to compare.
 * @param n2 Second number to compare.
 * @return The minimum number among them.
 */
int		min(long n1, int n2);

#endif
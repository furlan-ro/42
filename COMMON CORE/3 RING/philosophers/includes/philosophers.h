/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 14:01:27 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/01 16:19:16 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

# define COLOR_RESET	"\033[0m"
# define COLOR_FORK		"\033[33m"
# define COLOR_EAT		"\033[32m"
# define COLOR_SLEEP	"\033[36m"
# define COLOR_THINK	"\033[35m"
# define COLOR_DIED		"\033[31m"

typedef struct s_config
{
	int				total_thinkers;
	int				time_until_death;
	int				time_for_meal;
	int				time_for_rest;
	int				required_meals;
	long			start_moment;
	int				dinner_finished;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	end_lock;
	pthread_mutex_t	eating_lock;
}	t_config;

typedef struct s_thinker
{
	int				number;
	int				meals_consumed;
	long			last_eating_time;
	pthread_t		lifecycle;
	pthread_mutex_t	*first_utensil;
	pthread_mutex_t	*second_utensil;
	t_config		*rules;
}	t_thinker;

typedef struct s_dinner
{
	t_thinker		*thinkers;
	pthread_mutex_t	*utensils;
	pthread_t		supervisor;
	t_config		rules;
}	t_dinner;

/* main.c */
int		main(int argc, char **argv);

/* input_handler.c */
int		convert_to_number(const char *str);
int		process_input(int argc, char **argv, t_config *rules);
int		verify_input(t_config *rules);

/* dinner_setup.c */
int		prepare_dinner(t_dinner *dinner);
int		prepare_thinkers(t_dinner *dinner);
void	begin_dinner(t_dinner *dinner);
void	finish_dinner(t_dinner *dinner);

/* lock_setup.c */
int		setup_locks(t_dinner *dinner);
int		setup_control_locks(t_dinner *dinner);
int		setup_utensil_locks(t_dinner *dinner);
void	destroy_control_locks(t_dinner *dinner);
void	destroy_all_locks(t_dinner *dinner);

/* thinker_routine.c */
void	*thinker_lifecycle(void *arg);

/* thinker_behavior.c */
void	grab_utensils(t_thinker *thinker);
void	release_utensils(t_thinker *thinker);
void	consume_meal(t_thinker *thinker);
void	rest_and_ponder(t_thinker *thinker);

/* watchdog.c */
void	*supervisor_routine(void *arg);
int		verify_death(t_dinner *dinner);
int		verify_meals_done(t_dinner *dinner);
void	handle_death_event(t_thinker *thinker, t_config *rules, char *message);
void	terminate_dinner(t_config *rules);

/* helpers.c */
long	get_current_time(void);
void	precise_sleep(long milliseconds);
void	display_action(t_thinker *thinker, char *action);
int		is_dinner_over(t_thinker *thinker);

#endif
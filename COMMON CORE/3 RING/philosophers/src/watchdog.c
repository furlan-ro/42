/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   watchdog.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 17:26:08 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/03 14:02:06 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	*supervisor_routine(void *arg)
{
	t_dinner	*dinner;

	dinner = (t_dinner *)arg;
	while (1)
	{
		if (verify_death(dinner))
			break ;
		if (verify_meals_done(dinner))
			break ;
		usleep(1000);
	}
	return (NULL);
}

int	verify_death(t_dinner *dinner)
{
	int		i;
	long	time_since_meal;
	long	current_time;

	i = 0;
	while (i < dinner->rules.total_thinkers)
	{
		pthread_mutex_lock(&dinner->rules.eating_lock);
		current_time = get_current_time();
		time_since_meal = current_time - dinner->thinkers[i].last_eating_time;
		pthread_mutex_unlock(&dinner->rules.eating_lock);
		if (time_since_meal >= dinner->rules.time_until_death)
		{
			handle_death_event(&dinner->thinkers[i], &dinner->rules, "died");
			return (1);
		}
		i++;
	}
	return (0);
}

int	verify_meals_done(t_dinner *dinner)
{
	int	i;

	if (dinner->rules.required_meals == -1)
		return (0);
	i = 0;
	while (i < dinner->rules.total_thinkers)
	{
		pthread_mutex_lock(&dinner->rules.eating_lock);
		if (dinner->thinkers[i].meals_consumed < dinner->rules.required_meals)
		{
			pthread_mutex_unlock(&dinner->rules.eating_lock);
			return (0);
		}
		pthread_mutex_unlock(&dinner->rules.eating_lock);
		i++;
	}
	terminate_dinner(&dinner->rules);
	return (1);
}

void	handle_death_event(t_thinker *thinker, t_config *rules, char *message)
{
	display_action(thinker, message);
	pthread_mutex_lock(&rules->end_lock);
	rules->dinner_finished = 1;
	pthread_mutex_unlock(&rules->end_lock);
}

void	terminate_dinner(t_config *rules)
{
	pthread_mutex_lock(&rules->end_lock);
	rules->dinner_finished = 1;
	pthread_mutex_unlock(&rules->end_lock);
}

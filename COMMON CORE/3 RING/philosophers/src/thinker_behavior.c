/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thinker_behavior.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 17:03:34 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/03 14:01:53 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	grab_utensils(t_thinker *thinker)
{
	pthread_mutex_lock(thinker->first_utensil);
	display_action(thinker, "has taken a fork");
	if (thinker->second_utensil == NULL)
	{
		while (!is_dinner_over(thinker))
			usleep(1000);
		pthread_mutex_unlock(thinker->first_utensil);
		return ;
	}
	pthread_mutex_lock(thinker->second_utensil);
	display_action(thinker, "has taken a fork");
}

void	consume_meal(t_thinker *thinker)
{
	display_action(thinker, "is eating");
	pthread_mutex_lock(&thinker->rules->eating_lock);
	thinker->last_eating_time = get_current_time();
	thinker->meals_consumed++;
	pthread_mutex_unlock(&thinker->rules->eating_lock);
	precise_sleep(thinker->rules->time_for_meal);
}

void	release_utensils(t_thinker *thinker)
{
	if (thinker->second_utensil == NULL)
		return ;
	pthread_mutex_unlock(thinker->first_utensil);
	pthread_mutex_unlock(thinker->second_utensil);
}

void	rest_and_ponder(t_thinker *thinker)
{
	display_action(thinker, "is sleeping");
	precise_sleep(thinker->rules->time_for_rest);
	display_action(thinker, "is thinking");
	usleep(2000);
}

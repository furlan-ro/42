/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thinker_routine.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 17:19:53 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/03 13:42:38 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

void	*thinker_lifecycle(void *arg)
{
	t_thinker	*thinker;

	thinker = (t_thinker *)arg;
	if (thinker->number % 2 == 0)
	{
		pthread_mutex_lock(&thinker->rules->eating_lock);
		thinker->last_eating_time = get_current_time();
		pthread_mutex_unlock(&thinker->rules->eating_lock);
		usleep(thinker->rules->time_for_meal * 1000 / 2);
	}
	while (!is_dinner_over(thinker))
	{
		grab_utensils(thinker);
		consume_meal(thinker);
		release_utensils(thinker);
		rest_and_ponder(thinker);
	}
	return (NULL);
}

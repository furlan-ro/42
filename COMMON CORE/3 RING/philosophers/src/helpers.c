/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 12:57:30 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/03 15:19:53 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

long	get_current_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	precise_sleep(long milliseconds)
{
	long	start;
	long	elapsed;

	start = get_current_time();
	while (1)
	{
		elapsed = get_current_time() - start;
		if (elapsed >= milliseconds)
			break ;
		if (milliseconds - elapsed > 1)
			usleep((milliseconds - elapsed - 1) * 1000);
		else
			usleep(100);
	}
}

void	display_action(t_thinker *thinker, char *action)
{
	long	timestamp;
	char	*color;

	if (strncmp(action, "has taken a fork", 16) == 0)
		color = COLOR_FORK;
	else if (strncmp(action, "is eating", 9) == 0)
		color = COLOR_EAT;
	else if (strncmp(action, "is sleeping", 11) == 0)
		color = COLOR_SLEEP;
	else if (strncmp(action, "is thinking", 11) == 0)
		color = COLOR_THINK;
	else if (strncmp(action, "died", 4) == 0)
		color = COLOR_DIED;
	else
		color = COLOR_RESET;
	pthread_mutex_lock(&thinker->rules->print_lock);
	if (!thinker->rules->dinner_finished)
	{
		timestamp = get_current_time() - thinker->rules->start_moment;
		printf("%s%ld %d %s%s\n", color, timestamp, thinker->number, action,
			COLOR_RESET);
	}
	pthread_mutex_unlock(&thinker->rules->print_lock);
}

int	is_dinner_over(t_thinker *thinker)
{
	int	ended;

	pthread_mutex_lock(&thinker->rules->end_lock);
	ended = thinker->rules->dinner_finished;
	pthread_mutex_unlock(&thinker->rules->end_lock);
	return (ended);
}

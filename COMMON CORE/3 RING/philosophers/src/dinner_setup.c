/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner_setup.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 15:25:36 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/03 13:28:29 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

static void	assign_utensils(t_dinner *dinner, int i, int left, int right)
{
	if (dinner->rules.total_thinkers == 1)
	{
		dinner->thinkers[i].first_utensil = &dinner->utensils[0];
		dinner->thinkers[i].second_utensil = NULL;
	}
	else if (i % 2 == 0)
	{
		dinner->thinkers[i].first_utensil = &dinner->utensils[left];
		dinner->thinkers[i].second_utensil = &dinner->utensils[right];
	}
	else
	{
		dinner->thinkers[i].first_utensil = &dinner->utensils[right];
		dinner->thinkers[i].second_utensil = &dinner->utensils[left];
	}
}

int	prepare_thinkers(t_dinner *dinner)
{
	int	i;
	int	left;
	int	right;

	i = 0;
	while (i < dinner->rules.total_thinkers)
	{
		dinner->thinkers[i].number = i + 1;
		dinner->thinkers[i].meals_consumed = 0;
		dinner->thinkers[i].last_eating_time = 0;
		dinner->thinkers[i].rules = &dinner->rules;
		left = i;
		right = (i + 1) % dinner->rules.total_thinkers;
		assign_utensils(dinner, i, left, right);
		i++;
	}
	return (0);
}

static int	allocate_dinner_resources(t_dinner *dinner)
{
	dinner->thinkers = malloc(sizeof(t_thinker) * dinner->rules.total_thinkers);
	if (!dinner->thinkers)
	{
		printf("Failed to allocate memory for philosophers\n");
		return (-1);
	}
	dinner->utensils = malloc(sizeof(pthread_mutex_t)
			* dinner->rules.total_thinkers);
	if (!dinner->utensils)
	{
		printf("Failed to allocate memory for the utensils\n");
		free(dinner->thinkers);
		return (-1);
	}
	return (0);
}

int	prepare_dinner(t_dinner *dinner)
{
	if (allocate_dinner_resources(dinner) == -1)
		return (-1);
	if (setup_locks(dinner) == -1)
	{
		free(dinner->thinkers);
		free(dinner->utensils);
		return (-1);
	}
	if (prepare_thinkers(dinner) == -1)
	{
		finish_dinner(dinner);
		return (-1);
	}
	return (0);
}

void	begin_dinner(t_dinner *dinner)
{
	int	i;

	dinner->rules.start_moment = get_current_time();
	i = 0;
	while (i < dinner->rules.total_thinkers)
	{
		pthread_mutex_lock(&dinner->rules.eating_lock);
		dinner->thinkers[i].last_eating_time = dinner->rules.start_moment;
		pthread_mutex_unlock(&dinner->rules.eating_lock);
		pthread_create(&dinner->thinkers[i].lifecycle, NULL, thinker_lifecycle,
			&dinner->thinkers[i]);
		i++;
	}
	pthread_create(&dinner->supervisor, NULL, supervisor_routine, dinner);
}

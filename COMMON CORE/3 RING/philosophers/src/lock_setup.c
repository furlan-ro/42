/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lock_setup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 14:44:05 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/27 15:20:51 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	setup_locks(t_dinner *dinner)
{
	if (setup_control_locks(dinner) == -1)
		return (-1);
	if (setup_utensil_locks(dinner) == -1)
		return (-1);
	return (0);
}

int	setup_control_locks(t_dinner *dinner)
{
	if (pthread_mutex_init(&dinner->rules.print_lock, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&dinner->rules.end_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&dinner->rules.print_lock);
		return (-1);
	}
	if (pthread_mutex_init(&dinner->rules.eating_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&dinner->rules.print_lock);
		pthread_mutex_destroy(&dinner->rules.end_lock);
		return (-1);
	}
	return (0);
}

int	setup_utensil_locks(t_dinner *dinner)
{
	int	i;

	i = 0;
	while (i < dinner->rules.total_thinkers)
	{
		if (pthread_mutex_init(&dinner->utensils[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&dinner->utensils[i]);
			destroy_control_locks(dinner);
			return (-1);
		}
		i++;
	}
	return (0);
}

void	destroy_control_locks(t_dinner *dinner)
{
	pthread_mutex_destroy(&dinner->rules.print_lock);
	pthread_mutex_destroy(&dinner->rules.end_lock);
	pthread_mutex_destroy(&dinner->rules.eating_lock);
}

void	destroy_all_locks(t_dinner *dinner)
{
	int	i;

	if (dinner->utensils)
	{
		i = 0;
		while (i < dinner->rules.total_thinkers)
			pthread_mutex_destroy(&dinner->utensils[i++]);
	}
	destroy_control_locks(dinner);
}

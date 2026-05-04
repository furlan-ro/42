/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 11:17:41 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/01 16:09:41 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	convert_to_number(const char *str)
{
	int	result;
	int	sign;
	int	i;

	sign = 1;
	result = 0;
	i = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
		result = result * 10 + (str[i++] - '0');
	return (result * sign);
}

int	process_input(int argc, char **argv, t_config *rules)
{
	if (argc < 5 || argc > 6)
	{
		printf("Usage: %s number_of_philosofers time_to_die ", argv[0]);
		printf("time_to_eat time_to_sleep ");
		printf("[number_of_times_each_philosofer_must_eat]\n");
		return (-1);
	}
	rules->total_thinkers = convert_to_number(argv[1]);
	rules->time_until_death = convert_to_number(argv[2]);
	rules->time_for_meal = convert_to_number(argv[3]);
	rules->time_for_rest = convert_to_number(argv[4]);
	if (argc == 6)
		rules->required_meals = convert_to_number(argv[5]);
	else
		rules->required_meals = -1;
	rules->dinner_finished = 0;
	return (0);
}

int	verify_input(t_config *rules)
{
	if (rules->total_thinkers <= 0 || rules->total_thinkers > 200)
	{
		printf("Error: Invalid number of philosofers (1 -200)\n");
		return (-1);
	}
	if (rules->time_until_death <= 0 || rules->time_for_meal <= 0
		|| rules->time_for_rest <= 0)
	{
		printf("Error: All times must be positive integers\n");
		return (-1);
	}
	if (rules->required_meals <= 0 && rules->required_meals != -1)
	{
		printf("Error: Number of meals must be greater than zero or -1\n");
		return (-1);
	}
	return (0);
}

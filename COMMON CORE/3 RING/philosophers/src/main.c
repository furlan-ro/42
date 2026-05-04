/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 14:03:07 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/12/01 16:20:50 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philosophers.h"

int	main(int argc, char **argv)
{
	t_dinner	dinner;
	int			i;

	if (argc < 5 || argc > 6)
	{
		printf("You must have the correct number of arguments\n");
		return (1);
	}
	if (process_input(argc, argv, &dinner.rules) == -1)
		return (1);
	if (verify_input(&dinner.rules) == -1)
		return (1);
	if (prepare_dinner(&dinner) == -1)
		return (1);
	begin_dinner(&dinner);
	i = 0;
	while (i < dinner.rules.total_thinkers)
	{
		pthread_join(dinner.thinkers[i].lifecycle, NULL);
		i++;
	}
	pthread_join(dinner.supervisor, NULL);
	finish_dinner(&dinner);
	return (0);
}

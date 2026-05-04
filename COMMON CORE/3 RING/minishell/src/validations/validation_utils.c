/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 16:20:33 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/10/24 16:36:18 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	is_valid_identifier(char *name)
{
	int	i;

	if (!name || !*name)
		return (0);
	if (!(name[0] >= 'a' && name[0] <= 'z') && !(name[0] >= 'A'
			&& name[0] <= 'Z') && name[0] != '_')
		return (0);
	i = 1;
	while (name[i])
	{
		if (!(name[i] >= 'a' && name[i] <= 'z') && !(name[i] >= 'A'
				&& name[i] <= 'Z') && !(name[i] >= '0' && name[i] <= '9')
			&& name[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

int	is_numeric_string(char *str)
{
	int	i;

	if (!str || !*str)
		return (0);
	i = 0;
	if (str[0] == '-' || str[0] == '+')
		i = 1;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

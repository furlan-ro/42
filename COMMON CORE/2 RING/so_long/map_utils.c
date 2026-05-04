/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:54:44 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/17 16:20:34 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	map_strlen(const char *str)
{
	int	len;

	if (!str)
		return (0);
	len = 0;
	while (str[len])
		len++;
	return (len);
}

int	validate_map_dimensions(t_game *game)
{
	if (game->map_width < 3 || game->map_height < 3)
	{
		ft_printf("Error: Map too small (minimum 3x3)\n");
		return (0);
	}
	return (1);
}

void	init_element_counters(int *players, int *exits)
{
	*players = 0;
	*exits = 0;
}

int	is_valid_element(char c)
{
	return (c == WALL || c == FLOOR || c == PLAYER || c == EXIT
		|| c == COLLECTIBLE);
}

void	count_element(char element, int *players, int *exits, int *collectibles)
{
	if (element == PLAYER)
		(*players)++;
	else if (element == EXIT)
		(*exits)++;
	else if (element == COLLECTIBLE)
		(*collectibles)++;
}

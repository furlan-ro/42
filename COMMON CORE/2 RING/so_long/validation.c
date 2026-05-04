/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:33:27 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/17 16:35:23 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	validate_map(t_game *game)
{
	if (!is_rectangular(game))
	{
		ft_printf("Error: Map is not rectangular\n");
		return (0);
	}
	if (!is_surrounded_by_walls(game))
	{
		ft_printf("Error: Map is not surrounded by walls\n");
		return (0);
	}
	if (!count_elements(game))
	{
		ft_printf("Error: Invalid map elements\n");
		return (0);
	}
	find_player_position(game);
	if (!is_path_valid(game))
	{
		ft_printf("Error: Invalid path in map\n");
		return (0);
	}
	ft_printf("Valid map: %d Pokeballs to collect\n", game->collectibles);
	return (1);
}

int	is_rectangular(t_game *game)
{
	int	i;
	int	first_line_len;

	first_line_len = ft_strlen(game->map[0]);
	i = 1;
	while (i < game->map_height)
	{
		if (ft_strlen(game->map[i]) != first_line_len)
			return (0);
		i++;
	}
	return (1);
}

int	is_surrounded_by_walls(t_game *game)
{
	int	i;

	i = 0;
	while (i < game->map_width)
	{
		if (game->map[0][i] != WALL)
			return (0);
		if (game->map[game->map_height - 1][i] != WALL)
			return (0);
		i++;
	}
	i = 0;
	while (i < game->map_height)
	{
		if (game->map[i][0] != WALL)
			return (0);
		if (game->map[i][game->map_width - 1] != WALL)
			return (0);
		i++;
	}
	return (1);
}

int	count_elements(t_game *game)
{
	int	x;
	int	y;
	int	players;
	int	exits;

	players = 0;
	exits = 0;
	game->collectibles = 0;
	y = -1;
	while (++y < game->map_height)
	{
		x = -1;
		while (++x < game->map_width)
		{
			if (game->map[y][x] == PLAYER)
				players++;
			else if (game->map[y][x] == EXIT)
				exits++;
			else if (game->map[y][x] == COLLECTIBLE)
				game->collectibles++;
			else if (game->map[y][x] != WALL && game->map[y][x] != FLOOR)
				return (0);
		}
	}
	return (players == 1 && exits == 1 && game->collectibles >= 1);
}

void	find_player_position(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			if (game->map[y][x] == PLAYER)
			{
				game->player.x = x;
				game->player.y = y;
				return ;
			}
			if (game->map[y][x] == EXIT)
			{
				game->exit.x = x;
				game->exit.y = y;
			}
			x++;
		}
		y++;
	}
}

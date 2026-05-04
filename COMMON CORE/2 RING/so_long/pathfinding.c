/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pathfinding.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:52:33 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/17 15:52:35 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	is_path_valid(t_game *game)
{
	char	**temp_map;
	int		result;

	init_pathfinding(game);
	temp_map = copy_map(game->map, game->map_height);
	if (!temp_map)
		return (0);
	flood_fill(temp_map, game->player.x, game->player.y, game);
	result = (game->temp_collectibles == 0 && game->exit_reachable == 1);
	free_map(temp_map);
	return (result);
}

char	**copy_map(char **map, int height)
{
	char	**new_map;
	int		i;

	new_map = malloc(sizeof(char *) * (height + 1));
	if (!new_map)
		return (NULL);
	i = 0;
	while (i < height)
	{
		new_map[i] = ft_strdup(map[i]);
		if (!new_map[i])
		{
			free_map(new_map);
			return (NULL);
		}
		i++;
	}
	new_map[i] = NULL;
	return (new_map);
}

int	flood_fill(char **map, int x, int y, t_game *game)
{
	if (x < 0 || x >= game->map_width || y < 0 || y >= game->map_height)
		return (0);
	if (map[y][x] == WALL || map[y][x] == VISITED)
		return (0);
	if (map[y][x] == COLLECTIBLE)
		game->temp_collectibles--;
	if (map[y][x] == EXIT)
		game->exit_reachable = 1;
	map[y][x] = VISITED;
	flood_fill(map, x + 1, y, game);
	flood_fill(map, x - 1, y, game);
	flood_fill(map, x, y + 1, game);
	flood_fill(map, x, y - 1, game);
	return (1);
}

void	init_pathfinding(t_game *game)
{
	game->temp_collectibles = game->collectibles;
	game->exit_reachable = 0;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_linux.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 16:00:55 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/18 16:01:01 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	cleanup_game(t_game *game)
{
	if (game->map)
		free_map(game->map);
	free_sprites(game);
	destroy_window(game);
	destroy_mlx(game);
}

void	free_sprites(t_game *game)
{
	if (game->pikachu.img)
		mlx_destroy_image(game->mlx, game->pikachu.img);
	if (game->pokeball.img)
		mlx_destroy_image(game->mlx, game->pokeball.img);
	if (game->grass.img)
		mlx_destroy_image(game->mlx, game->grass.img);
	if (game->tree.img)
		mlx_destroy_image(game->mlx, game->tree.img);
	if (game->pokecenter.img)
		mlx_destroy_image(game->mlx, game->pokecenter.img);
}

void	free_map(char **map)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

void	destroy_window(t_game *game)
{
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
}

void	destroy_mlx(t_game *game)
{
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}

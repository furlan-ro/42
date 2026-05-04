/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 16:26:26 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/18 15:50:29 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	render_game(t_game *game)
{
	int	x;
	int	y;

	mlx_clear_window(game->mlx, game->win);
	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			render_tile(game, game->map[y][x], x, y);
			x++;
		}
		y++;
	}
	render_ui(game);
}

void	render_tile(t_game *game, char tile, int x, int y)
{
	int	pixel_x;
	int	pixel_y;

	pixel_x = x * TILE_SIZE;
	pixel_y = y * TILE_SIZE;
	put_sprite(game, game->grass, pixel_x, pixel_y);
	if (tile == WALL)
		put_sprite(game, game->tree, pixel_x, pixel_y);
	else if (tile == COLLECTIBLE)
		put_sprite(game, game->pokeball, pixel_x, pixel_y);
	else if (tile == EXIT)
		put_sprite(game, game->pokecenter, pixel_x, pixel_y);
	else if (tile == PLAYER)
		put_sprite(game, game->pikachu, pixel_x, pixel_y);
}

void	put_sprite(t_game *game, t_img sprite, int x, int y)
{
	if (sprite.img)
		mlx_put_image_to_window(game->mlx, game->win, sprite.img, x, y);
}

void	render_ui(t_game *game)
{
	put_ui_text(game);
	display_move_count(game);
	display_pokeball_count(game);
}

void	put_ui_text(t_game *game)
{
	mlx_string_put(game->mlx, game->win, 10, 20, 0xFFFFFF, "Pokemon Adventure");
	mlx_string_put(game->mlx, game->win, 10, 40, 0xFFFF00, "Moves:");
	mlx_string_put(game->mlx, game->win, 10, 60, 0xFF6B6B, "Pokeballs:");
}

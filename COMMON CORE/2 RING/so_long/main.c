/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:32:34 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/17 16:33:27 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		ft_printf("Usage: ./so_long <map.ber>\n");
		return (1);
	}
	ft_printf("Starting Pokemon Adventure...\n");
	init_game(&game);
	if (!parse_map(&game, argv[1]))
	{
		error_exit("Failed to load map");
		return (1);
	}
	if (!validate_map(&game))
	{
		error_exit("Invalid map");
		return (1);
	}
	load_sprites(&game);
	create_window(&game);
	render_game(&game);
	setup_hooks(&game);
	mlx_loop(game.mlx);
	return (0);
}

void	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		error_exit("Failed to initialize MLX");
	game->map = NULL;
	game->map_width = 0;
	game->map_height = 0;
	game->collectibles = 0;
	game->collected = 0;
	game->moves = 0;
	game->player.x = 0;
	game->player.y = 0;
	game->exit.x = 0;
	game->exit.y = 0;
	game->temp_collectibles = 0;
	game->exit_reachable = 0;
}

void	load_sprites(t_game *game)
{
	game->pikachu.img = mlx_xpm_file_to_image(game->mlx, "sprites/pikachu.xpm",
			&game->pikachu.width, &game->pikachu.height);
	game->pokeball.img = mlx_xpm_file_to_image(game->mlx,
			"sprites/pokeball.xpm", &game->pokeball.width,
			&game->pokeball.height);
	game->grass.img = mlx_xpm_file_to_image(game->mlx, "sprites/grass.xpm",
			&game->grass.width, &game->grass.height);
	game->tree.img = mlx_xpm_file_to_image(game->mlx, "sprites/tree.xpm",
			&game->tree.width, &game->tree.height);
	game->pokecenter.img = mlx_xpm_file_to_image(game->mlx,
			"sprites/pokecenter.xpm", &game->pokecenter.width,
			&game->pokecenter.height);
	if (!game->pikachu.img || !game->pokeball.img || !game->grass.img
		|| !game->tree.img || !game->pokecenter.img)
		error_exit("Failed to load sprites");
}

void	create_window(t_game *game)
{
	int	width;
	int	height;

	width = game->map_width * TILE_SIZE;
	height = game->map_height * TILE_SIZE;
	game->win = mlx_new_window(game->mlx, width, height, "Pokemon Adventure");
	if (!game->win)
		error_exit("Failed to create window");
}

void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 2, 1L << 0, key_press, game);
	mlx_hook(game->win, 17, 1L << 17, close_game, game);
}

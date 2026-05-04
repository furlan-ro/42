/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 16:26:12 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/18 15:50:54 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	move_player(t_game *game, int dx, int dy)
{
	int	new_x;
	int	new_y;

	new_x = game->player.x + dx;
	new_y = game->player.y + dy;
	if (!is_valid_move(game, new_x, new_y))
		return ;
	if (game->map[new_y][new_x] == COLLECTIBLE)
		collect_pokeball(game, new_x, new_y);
	if (game->map[new_y][new_x] == EXIT
		&& game->collected == game->collectibles)
		success_exit(game);
	if (game->map[new_y][new_x] == EXIT && game->collected < game->collectibles)
	{
		ft_printf("Collect all Pokeballs first! Remaining: %d\n",
			game->collectibles - game->collected);
		return ;
	}
	update_player_position(game, new_x, new_y);
	print_move_status(game);
	render_game(game);
}

int	is_valid_move(t_game *game, int x, int y)
{
	if (x < 0 || x >= game->map_width)
		return (0);
	if (y < 0 || y >= game->map_height)
		return (0);
	if (game->map[y][x] == WALL)
		return (0);
	return (1);
}

void	collect_pokeball(t_game *game, int x, int y)
{
	game->collected++;
	game->map[y][x] = FLOOR;
	ft_printf("Pikachu collected a Pokeball! (%d/%d)\n", game->collected,
		game->collectibles);
	if (game->collected == game->collectibles)
	{
		ft_printf("All Pokeballs collected!\n");
		ft_printf("Now you can enter the Pokemon Center!\n");
	}
}

void	update_player_position(t_game *game, int x, int y)
{
	game->map[game->player.y][game->player.x] = FLOOR;
	game->player.x = x;
	game->player.y = y;
	game->map[y][x] = PLAYER;
	game->moves++;
}

void	print_move_status(t_game *game)
{
	ft_printf("Moves: %d | Pokeballs: %d/%d\n", game->moves, game->collected,
		game->collectibles);
}

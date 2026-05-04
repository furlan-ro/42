/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:35:56 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/18 15:53:02 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		close_game(game);
	else if (keycode == KEY_W || keycode == KEY_UP)
		move_player(game, 0, -1);
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		move_player(game, 0, 1);
	else if (keycode == KEY_A || keycode == KEY_LEFT)
		move_player(game, -1, 0);
	else if (keycode == KEY_D || keycode == KEY_RIGHT)
		move_player(game, 1, 0);
	return (0);
}

int	close_game(t_game *game)
{
	cleanup_game(game);
	exit(0);
	return (0);
}

void	error_exit(char *message)
{
	ft_printf("Error: %s\n", message);
	exit(1);
}

void	success_exit(t_game *game)
{
	ft_printf("\nCongratulations! You collected all Pokeballs!\n");
	print_success_message(game);
	cleanup_game(game);
	exit(0);
}

void	print_success_message(t_game *game)
{
	ft_printf("Total moves: %d\n", game->moves);
	ft_printf("Thanks for playing Pokemon Adventure!\n");
}

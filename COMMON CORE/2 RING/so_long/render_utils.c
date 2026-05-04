/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:53:22 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/18 15:49:24 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	*convert_to_string(int num)
{
	return (ft_itoa(num));
}

void	display_move_count(t_game *game)
{
	char	*moves_str;

	moves_str = convert_to_string(game->moves);
	if (moves_str)
	{
		mlx_string_put(game->mlx, game->win, 100, 40, 0xFFFFFF, moves_str);
		free(moves_str);
	}
}

void	display_pokeball_count(t_game *game)
{
	char	*collected_str;
	char	*total_str;

	collected_str = convert_to_string(game->collected);
	total_str = convert_to_string(game->collectibles);
	if (collected_str && total_str)
	{
		mlx_string_put(game->mlx, game->win, 100, 60, 0xFFFFFF, collected_str);
		mlx_string_put(game->mlx, game->win, 120, 60, 0xFFFFFF, "/");
		mlx_string_put(game->mlx, game->win, 130, 60, 0xFFFFFF, total_str);
	}
	free_ui_strings(collected_str, total_str, NULL);
}

void	free_ui_strings(char *s1, char *s2, char *s3)
{
	if (s1)
		free(s1);
	if (s2)
		free(s2);
	if (s3)
		free(s3);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 16:25:46 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/17 16:57:04 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# ifdef __APPLE__
#  include <mlx.h>
# else
#  include "../minilibx-linux/mlx.h"
# endif

# include "ft_printf/ft_printf.h"
# include "get_next_line.h"
# include "libft/libft.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_UP 65362
# define KEY_DOWN 65364
# define KEY_LEFT 65361
# define KEY_RIGHT 65363

# define WALL '1'
# define FLOOR '0'
# define COLLECTIBLE 'C'
# define EXIT 'E'
# define PLAYER 'P'
# define VISITED 'V'

# define TILE_SIZE 32

typedef struct s_img
{
	void	*img;
	int		width;
	int		height;
}			t_img;

typedef struct s_pos
{
	int		x;
	int		y;
}			t_pos;

typedef struct s_game
{
	void	*mlx;
	void	*win;
	char	**map;
	int		map_width;
	int		map_height;
	int		collectibles;
	int		collected;
	int		moves;
	t_pos	player;
	t_pos	exit;
	t_img	pikachu;
	t_img	pokeball;
	t_img	grass;
	t_img	tree;
	t_img	pokecenter;
	int		temp_collectibles;
	int		exit_reachable;
}			t_game;

/* main.c */
int			main(int argc, char **argv);
void		init_game(t_game *game);
void		load_sprites(t_game *game);
void		create_window(t_game *game);
void		setup_hooks(t_game *game);

/* parsing.c */
int			parse_map(t_game *game, char *filename);
int			read_map_file(int fd, char ***temp_map);
void		process_map_data(t_game *game, char **temp_map, int count);
int			allocate_map(t_game *game, char **temp_map, int count);
int			check_file_extension(char *filename, char *extension);

/* validation.c */
int			validate_map(t_game *game);
int			is_rectangular(t_game *game);
int			is_surrounded_by_walls(t_game *game);
int			count_elements(t_game *game);
void		find_player_position(t_game *game);

/* pathfinding.c */
int			is_path_valid(t_game *game);
char		**copy_map(char **map, int height);
int			flood_fill(char **map, int x, int y, t_game *game);
void		init_pathfinding(t_game *game);

/* movement.c */
void		move_player(t_game *game, int dx, int dy);
int			is_valid_move(t_game *game, int x, int y);
void		collect_pokeball(t_game *game, int x, int y);
void		update_player_position(t_game *game, int x, int y);
void		print_move_status(t_game *game);

/* render.c */
void		render_game(t_game *game);
void		render_tile(t_game *game, char tile, int x, int y);
void		put_sprite(t_game *game, t_img sprite, int x, int y);
void		render_ui(t_game *game);
void		put_ui_text(t_game *game);

/* render_utils.c */
char		*convert_to_string(int num);
void		display_move_count(t_game *game);
void		display_pokeball_count(t_game *game);
void		free_ui_strings(char *s1, char *s2, char *s3);

/* events.c */
int			key_press(int keycode, t_game *game);
int			close_game(t_game *game);
void		error_exit(char *message);
void		success_exit(t_game *game);
void		print_success_message(t_game *game);

/* cleanup.c */
void		cleanup_game(t_game *game);
void		free_sprites(t_game *game);
void		free_map(char **map);
void		destroy_window(t_game *game);
void		destroy_mlx(t_game *game);

/* map_utils.c */
int			map_strlen(const char *str);
int			validate_map_dimensions(t_game *game);
void		init_element_counters(int *players, int *exits);
int			is_valid_element(char c);
void		count_element(char element, int *players, int *exits,
				int *collectibles);

#endif
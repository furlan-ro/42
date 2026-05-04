/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:33:02 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/09/17 16:50:17 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	parse_map(t_game *game, char *filename)
{
	int		fd;
	char	**temp_map;
	int		line_count;

	if (!check_file_extension(filename, ".ber"))
	{
		ft_printf("Error: File must have .ber extension\n");
		return (0);
	}
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		ft_printf("Error: Cannot open file %s\n", filename);
		return (0);
	}
	line_count = read_map_file(fd, &temp_map);
	close(fd);
	if (line_count <= 0)
		return (0);
	process_map_data(game, temp_map, line_count);
	return (1);
}

int	read_map_file(int fd, char ***temp_map)
{
	char	*line;
	int		line_count;

	*temp_map = malloc(sizeof(char *) * 1000);
	if (!*temp_map)
		return (0);
	line_count = 0;
	line = get_next_line(fd);
	while (line != NULL)
	{
		if (line[ft_strlen(line) - 1] == '\n')
			line[ft_strlen(line) - 1] = '\0';
		(*temp_map)[line_count] = line;
		line_count++;
		line = get_next_line(fd);
	}
	if (line_count == 0)
	{
		free(*temp_map);
		return (0);
	}
	return (line_count);
}

void	process_map_data(t_game *game, char **temp_map, int count)
{
	game->map_height = count;
	game->map_width = ft_strlen(temp_map[0]);
	if (!allocate_map(game, temp_map, count))
		return ;
	ft_printf("Map loaded: %dx%d\n", game->map_width, game->map_height);
}

int	allocate_map(t_game *game, char **temp_map, int count)
{
	int	i;

	game->map = malloc(sizeof(char *) * (count + 1));
	if (!game->map)
	{
		ft_printf("Error: Memory allocation failed\n");
		i = 0;
		while (i < count)
			free(temp_map[i++]);
		free(temp_map);
		return (0);
	}
	i = 0;
	while (i < count)
	{
		game->map[i] = temp_map[i];
		i++;
	}
	game->map[i] = NULL;
	free(temp_map);
	return (1);
}

int	check_file_extension(char *filename, char *extension)
{
	int	filename_len;
	int	ext_len;

	filename_len = ft_strlen(filename);
	ext_len = ft_strlen(extension);
	if (filename_len < ext_len)
		return (0);
	return (ft_strncmp(filename + filename_len - ext_len, extension,
			ext_len) == 0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 15:45:50 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/07/30 14:39:54 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_line(char *result)
{
	size_t	i;
	size_t	j;
	char	*line;

	if (!result || result[0] == '\0')
		return (NULL);
	i = 0;
	while (result[i] && result[i] != '\n')
		i++;
	if (result[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = result[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

static char	*ft_next(char *result)
{
	size_t	i;
	size_t	j;
	char	*buffer;

	i = 0;
	while (result[i] && result[i] != '\n')
		i++;
	if (!result[i])
		return ((free(result), NULL));
	i++;
	buffer = malloc(ft_strlen_gnl(result + i) + 1);
	if (!buffer)
		return (NULL);
	j = 0;
	while (result[i])
	{
		buffer[j] = result[i];
		i++;
		j++;
	}
	buffer[j] = '\0';
	return (free(result), buffer);
}

static char	*init_result(char *result, char *gnl_buffer)
{
	if (!result)
	{
		result = malloc(1);
		if (!result)
		{
			free(gnl_buffer);
			return (NULL);
		}
		result[0] = '\0';
	}
	return (result);
}

static char	*read_file(int fd, char *result)
{
	char	*temp;
	char	*gnl_buffer;
	ssize_t	bytes_read;

	gnl_buffer = malloc(BUFFER_SIZE + 1);
	if (!gnl_buffer)
		return (NULL);
	result = init_result(result, gnl_buffer);
	if (!result)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr(result, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, gnl_buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(gnl_buffer), free(result), NULL);
		gnl_buffer[bytes_read] = '\0';
		temp = result;
		result = ft_strjoin_gnl(result, gnl_buffer);
		free(temp);
		if (!result)
			return (free(gnl_buffer), NULL);
	}
	return ((free(gnl_buffer), result));
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = read_file(fd, buffer);
	if (!buffer)
		return (NULL);
	line = ft_line(buffer);
	if (!line)
	{
		free(buffer);
		buffer = NULL;
		return (NULL);
	}
	buffer = ft_next(buffer);
	if (!buffer || *buffer == '\0')
	{
		free(buffer);
		buffer = NULL;
	}
	return (line);
}

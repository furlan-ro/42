/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 13:54:26 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/05 16:13:22 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static char	*build_full_path(char *dir, char *command)
{
	char	*result;
	int		total_len;
	int		i;
	int		j;

	total_len = ft_strlen(dir) + ft_strlen(command) + 2;
	result = malloc(total_len);
	if (!result)
		return (NULL);
	i = 0;
	while (dir[i])
	{
		result[i] = dir[i];
		i++;
	}
	result[i++] = '/';
	j = 0;
	while (command[j])
		result[i++] = command[j++];
	result[i] = '\0';
	return (result);
}

static void	free_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

static char	*search_in_path(char **directories, char *command)
{
	char	*full_path;
	int		i;

	i = 0;
	while (directories[i])
	{
		full_path = build_full_path(directories[i], command);
		if (full_path && access(full_path, X_OK) == 0)
		{
			free_array(directories);
			return (full_path);
		}
		if (full_path)
			free(full_path);
		i++;
	}
	free_array(directories);
	return (NULL);
}

static char	*get_path_env(char **env)
{
	int	index;

	index = find_env_var_index(env, "PATH");
	if (index < 0)
		return (NULL);
	return (env[index] + 5);
}

char	*find_command_path(char *command, char **env)
{
	char	*path_env;
	char	**directories;

	if (ft_strchr(command, '/'))
	{
		if (access(command, F_OK) == 0)
			return (ft_strdup(command));
		return (NULL);
	}
	path_env = get_path_env(env);
	if (!path_env)
		return (NULL);
	directories = ft_split(path_env, ':');
	if (!directories)
		return (NULL);
	return (search_in_path(directories, command));
}

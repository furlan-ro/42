/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 13:31:55 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/10/24 16:34:14 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	count_env_vars(char **env)
{
	int	count;

	count = 0;
	while (env[count])
		count++;
	return (count);
}

char	**allocate_new_env(char **old_env, int new_size)
{
	char	**new_env;
	int		i;
	int		old_size;

	old_size = count_env_vars(old_env);
	new_env = malloc(sizeof(char *) * (new_size + 1));
	if (!new_env)
		return (NULL);
	i = 0;
	while (i < old_size && i < new_size)
	{
		new_env[i] = old_env[i];
		i++;
	}
	new_env[new_size] = NULL;
	return (new_env);
}

char	*create_env_string(char *name, char *value)
{
	char	*result;
	int		total_len;
	int		i;
	int		j;

	total_len = ft_strlen(name) + ft_strlen(value) + 2;
	result = malloc(total_len);
	if (!result)
		return (NULL);
	i = 0;
	while (name[i])
	{
		result[i] = name[i];
		i++;
	}
	result[i++] = '=';
	j = 0;
	while (value[j])
		result[i++] = value[j++];
	result[i] = '\0';
	return (result);
}

int	find_env_var_index(char **env, char *name)
{
	int	i;
	int	name_len;

	name_len = ft_strlen(name);
	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], name, name_len) == 0 && env[i][name_len] == '=')
			return (i);
		i++;
	}
	return (-1);
}

void	clear_env_vars(char **env)
{
	int	i;

	if (!env)
		return ;
	i = 0;
	while (env[i])
	{
		free(env[i]);
		i++;
	}
	free(env);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_management.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 13:46:44 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/10/29 11:20:16 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	**replace_env_var(char **env, int index, char *new_var)
{
	char	*old_var;

	old_var = env[index];
	env[index] = new_var;
	free(old_var);
	return (env);
}

static char	**add_env_var(char **env, char *new_var)
{
	char	**new_env;
	int		old_size;
	int		i;

	old_size = count_env_vars(env);
	new_env = allocate_new_env(env, old_size + 1);
	if (!new_env)
		return (env);
	i = 0;
	while (i < old_size)
	{
		new_env[i] = env[i];
		i++;
	}
	new_env[old_size] = new_var;
	free(env);
	return (new_env);
}

char	**set_env_var(char **env, char *name, char *value)
{
	char	*new_var;
	int		index;

	if (!ft_strcmp(name, "?"))
	{
		new_var = create_env_string(name, value);
		if (!new_var)
			return (env);
		index = find_env_var_index(env, name);
		if (index >= 0)
			return (replace_env_var(env, index, new_var));
		else
			return (add_env_var(env, new_var));
	}
	if (!is_valid_identifier(name))
		return (env);
	new_var = create_env_string(name, value);
	if (!new_var)
		return (env);
	index = find_env_var_index(env, name);
	if (index >= 0)
		return (replace_env_var(env, index, new_var));
	else
		return (add_env_var(env, new_var));
}

static void	shift_env_left(char **env, int start_index)
{
	int	i;

	i = start_index;
	while (env[i + 1])
	{
		env[i] = env[i + 1];
		i++;
	}
	env[i] = NULL;
}

char	**unset_env_var(char **env, char *name)
{
	int		index;
	char	*old_var;

	if (!is_valid_identifier(name))
		return (env);
	index = find_env_var_index(env, name);
	if (index < 0)
		return (env);
	old_var = env[index];
	shift_env_left(env, index);
	free(old_var);
	return (env);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_env.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 14:32:14 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/11 16:08:00 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	print_declare_format(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		printf("declare -x %s\n", env[i]);
		i++;
	}
}

static int	handle_invalid_identifier(char *name, char *equal_pos)
{
	ft_fprintf(stderr, "minishell: export: `%s': "
		"not a valid identifier\n", name);
	if (equal_pos)
		*equal_pos = '=';
	return (1);
}

static char	**process_export_assignment(char **env, char *arg, int *err)
{
	char	*equal_pos;
	char	*name;
	char	*value;
	char	**new_env;

	equal_pos = ft_strchr(arg, '=');
	if (!equal_pos)
	{
		if (!is_valid_identifier(arg))
			*err = handle_invalid_identifier(arg, NULL);
		return (env);
	}
	*equal_pos = '\0';
	name = arg;
	value = equal_pos + 1;
	if (!is_valid_identifier(name))
	{
		*err = handle_invalid_identifier(name, equal_pos);
		return (env);
	}
	new_env = set_env_var(env, name, value);
	*equal_pos = '=';
	return (new_env);
}

int	builtin_export(char **args, char ***env)
{
	int	i;
	int	error;

	if (!args[1])
	{
		print_declare_format(*env);
		return (0);
	}
	i = 1;
	error = 0;
	while (args[i])
	{
		*env = process_export_assignment(*env, args[i], &error);
		i++;
	}
	return (error);
}

int	builtin_unset(char **args, char ***env)
{
	int	i;
	int	error;

	if (!args[1])
		return (0);
	i = 1;
	error = 0;
	while (args[i])
	{
		if (!is_valid_identifier(args[i]))
		{
			fprintf(stderr, "minishell: unset: `%s': \
not a valid identifier\n", args[i]);
			error = 1;
		}
		else
			*env = unset_env_var(*env, args[i]);
		i++;
	}
	return (error);
}

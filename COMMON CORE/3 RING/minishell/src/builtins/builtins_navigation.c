/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_navigation.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 14:18:42 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/11 16:05:47 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static char	**update_pwd_vars(char **env, char *oldpwd)
{
	char	*pwd;

	if (oldpwd)
		env = set_env_var(env, "OLDPWD", oldpwd);
	pwd = getcwd(NULL, 0);
	if (pwd)
	{
		env = set_env_var(env, "PWD", pwd);
		free(pwd);
	}
	return (env);
}

static char	*get_home_from_env(char **env)
{
	int		index;
	char	*home_var;

	index = find_env_var_index(env, "HOME");
	if (index < 0)
	{
		fprintf(stderr, "minishell: cd: HOME not set\n");
		return (NULL);
	}
	home_var = env[index];
	return (home_var + 5);
}

static char	*get_oldpwd_path(char **env)
{
	int		oldpwd_index;
	char	*path;

	oldpwd_index = find_env_var_index(env, "OLDPWD");
	if (oldpwd_index < 0)
	{
		fprintf(stderr, "minishell: cd: OLDPWD not set\n");
		return (NULL);
	}
	path = ft_strchr(env[oldpwd_index], '=') + 1;
	return (path);
}

static char	*determine_cd_path(char **args, char **env)
{
	char	*path;

	if (!args[1])
	{
		path = get_home_from_env(env);
		if (!path)
			return (NULL);
	}
	else if (ft_strcmp(args[1], "-") == 0)
	{
		path = get_oldpwd_path(env);
		if (!path)
			return (NULL);
	}
	else
		path = args[1];
	return (path);
}

int	builtin_cd(char **args, char ***env)
{
	char	*path;
	char	*oldpwd;

	if (args[1] && args[2])
	{
		ft_fprintf(stderr, "minishell: cd: too many arguments\n");
		return (1);
	}
	path = determine_cd_path(args, *env);
	if (!path)
		return (1);
	oldpwd = getcwd(NULL, 0);
	if (chdir(path) != 0)
	{
		perror("cd");
		if (oldpwd)
			free(oldpwd);
		return (1);
	}
	*env = update_pwd_vars(*env, oldpwd);
	if (oldpwd)
		free(oldpwd);
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_status.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 16:28:02 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/10/29 10:49:14 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	update_exit_status(char ***env, int status)
{
	char	*status_str;

	status_str = ft_itoa(status);
	if (!status_str)
		return ;
	*env = set_env_var(*env, "?", status_str);
	free(status_str);
}

char	*get_exit_status(char **env)
{
	int		index;
	char	*temp;

	index = find_env_var_index(env, "?");
	if (index < 0)
		return (ft_strdup("0"));
	temp = ft_strchr(env[index], '=');
	if (!temp)
		return (ft_strdup("0"));
	return (ft_strdup(temp + 1));
}

void	init_exit_status(char ***env)
{
	*env = set_env_var(*env, "?", "0");
}

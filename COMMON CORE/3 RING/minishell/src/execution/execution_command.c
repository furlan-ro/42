/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_command.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 01:05:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/10 10:55:56 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	execute_command(char **args, char **env)
{
	char	**env_ptr;

	if (!args || !args[0])
		return (0);
	if (is_builtin(args[0]))
	{
		env_ptr = env;
		return (execute_builtin(args, &env_ptr));
	}
	else
		return (execute_external_command(args, env));
}

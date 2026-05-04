/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 16:15:20 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/10 08:49:16 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	execute_external_command(char **args, char **env)
{
	char	*command_path;
	int		error_code;

	if (!args || !args[0])
		return (1);
	error_code = check_command_error(args[0]);
	if (error_code != 0)
		return (error_code);
	command_path = find_command_path(args[0], env);
	if (!command_path)
		return (handle_command_not_found(args[0]));
	return (fork_and_execute(command_path, args, env));
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_fork.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 10:56:11 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/11 16:05:47 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	handle_command_not_found(char *command)
{
	if (ft_strchr(command, '/'))
		ft_fprintf(stderr, "minishell: %s: No such file or directory\n",
			command);
	else
		ft_fprintf(stderr, "minishell: %s: command not found\n", command);
	return (127);
}

int	fork_and_execute(char *command_path, char **args, char **env)
{
	pid_t	pid;

	ignore_signals();
	pid = fork();
	if (pid == 0)
		return (handle_child_process(command_path, args, env));
	else if (pid > 0)
		return (handle_parent_process(pid, command_path));
	else
		return (handle_fork_error(command_path));
}

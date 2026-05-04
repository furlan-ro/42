/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 10:56:22 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/10 10:56:26 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	handle_child_process(char *command_path, char **args, char **env)
{
	reset_signals();
	execve(command_path, args, env);
	perror("execve failed");
	free(command_path);
	exit(127);
}

int	handle_parent_process(pid_t pid, char *command_path)
{
	int	status;
	int	sig;

	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
	{
		sig = WTERMSIG(status);
		init_signals();
		free(command_path);
		if (sig == SIGINT)
		{
			write(1, "\n", 1);
			return (130);
		}
		if (sig == SIGQUIT)
			return (131);
		return (1);
	}
	init_signals();
	free(command_path);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

int	handle_fork_error(char *command_path)
{
	perror("fork failed");
	init_signals();
	free(command_path);
	return (1);
}

int	check_command_error(char *command)
{
	struct stat	st;

	if (ft_strchr(command, '/') == NULL)
		return (0);
	if (access(command, F_OK) != 0)
		return (0);
	if (stat(command, &st) == 0 && S_ISDIR(st.st_mode))
	{
		fprintf(stderr, "minishell: %s: Is a directory\n", command);
		return (126);
	}
	if (access(command, X_OK) != 0)
	{
		fprintf(stderr, "minishell: %s: Permission denied\n", command);
		return (126);
	}
	return (0);
}

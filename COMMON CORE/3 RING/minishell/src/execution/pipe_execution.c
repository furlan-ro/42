/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_execution.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 13:30:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/05 16:04:57 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	setup_pipe_redirections(t_pipe_ctx *ctx)
{
	if (ctx->pipes && ctx->cmd_index > 0)
		dup2(ctx->pipes[ctx->cmd_index - 1][0], STDIN_FILENO);
	if (ctx->pipes && ctx->cmd_index < ctx->num_cmds - 1)
		dup2(ctx->pipes[ctx->cmd_index][1], STDOUT_FILENO);
	if (ctx->pipes && ctx->num_cmds > 1)
		close_pipes(ctx->pipes, ctx->num_cmds - 1);
}

static void	execute_external_cmd(char **argv, char **env)
{
	char	*cmd_path;

	cmd_path = find_command_path(argv[0], env);
	if (!cmd_path)
	{
		fprintf(stderr, "minishell: %s: command not found\n", argv[0]);
		exit(127);
	}
	execve(cmd_path, argv, env);
	free(cmd_path);
	exit(127);
}

static void	execute_pipe_child(t_cmd *cmd, t_pipe_ctx *ctx)
{
	char	**env_ptr;
	int		status;

	setup_pipe_redirections(ctx);
	if (apply_redirections(cmd->redirs) < 0)
		exit(1);
	reset_signals();
	if (is_builtin(cmd->argv[0]))
	{
		env_ptr = ctx->env;
		status = execute_builtin(cmd->argv, &env_ptr);
		exit(status);
	}
	else
		execute_external_cmd(cmd->argv, ctx->env);
}

static int	fork_and_execute_cmd(t_cmd *cmd, int idx, t_pipe_ctx *ctx)
{
	pid_t	pid;

	pid = fork();
	if (pid == 0)
	{
		ctx->cmd_index = idx;
		execute_pipe_child(cmd, ctx);
	}
	else if (pid < 0)
	{
		if (ctx->pipes)
		{
			close_pipes(ctx->pipes, ctx->num_cmds - 1);
			free_pipes(ctx->pipes, ctx->num_cmds - 1);
		}
		return (-1);
	}
	else
		ctx->pids[idx] = pid;
	return (0);
}

int	execute_fork_loop(t_cmd *cmds, t_pipe_ctx *ctx)
{
	int		i;
	t_cmd	*curr;

	i = 0;
	curr = cmds;
	while (curr)
	{
		if (fork_and_execute_cmd(curr, i, ctx) < 0)
			return (-1);
		curr = curr->next;
		i++;
	}
	return (0);
}

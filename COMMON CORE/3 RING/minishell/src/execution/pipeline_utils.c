/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 15:25:06 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/10 08:42:13 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int	get_exit_status_from_signal(int last_status);

static int	cleanup_and_wait(t_pipe_ctx *ctx)
{
	int	i;
	int	status;
	int	last_status;

	if (ctx->pipes)
		close_pipes(ctx->pipes, ctx->num_cmds - 1);
	i = 0;
	last_status = 0;
	while (i < ctx->num_cmds)
	{
		waitpid(ctx->pids[i], &status, 0);
		last_status = status;
		i++;
	}
	if (ctx->pipes)
		free_pipes(ctx->pipes, ctx->num_cmds - 1);
	return (get_exit_status_from_signal(last_status));
}

static int	get_exit_status_from_signal(int last_status)
{
	int	sig;

	if (WIFSIGNALED(last_status))
	{
		sig = WTERMSIG(last_status);
		if (sig == SIGINT)
			write(1, "\n", 1);
		if (sig == SIGINT)
			return (130);
		if (sig == SIGQUIT)
			return (131);
		return (128 + sig);
	}
	if (WIFEXITED(last_status))
		return (WEXITSTATUS(last_status));
	return (0);
}

static int	init_pipeline_context(t_pipe_ctx *ctx, t_cmd *cmds)
{
	ctx->num_cmds = count_commands(cmds);
	ctx->pipes = create_pipes(ctx->num_cmds - 1);
	if (!ctx->pipes && ctx->num_cmds > 1)
		return (-1);
	ctx->pids = malloc(sizeof(pid_t) * ctx->num_cmds);
	if (!ctx->pids)
		return (-1);
	ctx->cmd_index = 0;
	return (0);
}

int	execute_multi_cmd_pipeline(t_cmd *cmds, char **env)
{
	t_pipe_ctx	ctx;
	int			status;

	ctx.env = env;
	if (init_pipeline_context(&ctx, cmds) < 0)
		return (1);
	ignore_signals();
	if (execute_fork_loop(cmds, &ctx) < 0)
	{
		free(ctx.pids);
		init_signals();
		return (1);
	}
	status = cleanup_and_wait(&ctx);
	free(ctx.pids);
	init_signals();
	return (status);
}

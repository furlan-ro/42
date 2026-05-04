/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 10:41:06 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/11 16:05:47 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int	g_signal;

void	execute_ast(t_cmd *ast, char ***env)
{
	int		status;

	if (!ast->argv || !ast->argv[0])
		return ;
	if (ast->next || ast->redirs || !is_builtin(ast->argv[0]))
	{
		status = execute_pipeline(ast, *env);
		update_exit_status(env, status);
	}
	else
	{
		status = execute_builtin(ast->argv, env);
		update_exit_status(env, status);
	}
}

int	process_input(char *input, char ***env)
{
	t_cmd	*ast;
	int		syntax_error;

	if (!*input)
	{
		free(input);
		return (1);
	}
	add_history(input);
	ast = parse_line(input, &syntax_error, *env);
	if (ast)
	{
		execute_ast(ast, env);
		free_cmds(&ast);
	}
	free(input);
	return (1);
}

void	handle_signals(char ***env)
{
	if (g_signal == SIGINT)
	{
		update_exit_status(env, 130);
		g_signal = 0;
	}
	if (g_signal == SIGQUIT)
	{
		update_exit_status(env, 131);
		g_signal = 0;
	}
}

void	shell_loop(char ***env)
{
	char	*input;

	while (1)
	{
		input = readline("minishell$ ");
		handle_signals(env);
		if (!input)
		{
			printf("exit\n");
			break ;
		}
		if (!process_input(input, env))
			break ;
	}
}

int	main(int argc, char **argv, char **envp)
{
	char	**env;

	(void)argc;
	(void)argv;
	env = init_env(envp);
	if (!env)
		return (1);
	rl_catch_signals = 0;
	init_exit_status(&env);
	init_signals();
	shell_loop(&env);
	clear_env_vars(env);
	rl_clear_history();
	return (0);
}

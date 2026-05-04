/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/21 13:40:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/11 16:05:47 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_cmd	*parse_line(const char *input, int *syntax_error, char **env)
{
	t_token	*tokens;
	t_cmd	*cmds;

	*syntax_error = 0;
	if (!input || !*input)
		return (NULL);
	tokens = tokenize(input, env);
	if (!tokens)
		return (NULL);
	if (!validate_syntax(tokens))
	{
		*syntax_error = 1;
		printf("minishell: syntax error\n");
		free_tokens(&tokens);
		return (NULL);
	}
	cmds = build_all_cmds(tokens);
	free_tokens(&tokens);
	return (cmds);
}

/* Print the arguments of a single command in formatted style */
static void	print_argv(t_cmd *curr)
{
	int	i;

	printf("  argv: [");
	i = 0;
	while (curr->argv && curr->argv[i])
	{
		if (i > 0)
			printf(", ");
		printf("\"%s\"", curr->argv[i]);
		i++;
	}
	printf("]\n");
}

/* Debug function: print all commands in the command list
 * Shows command number, arguments, and pipe connections */
void	debug_print_cmds(t_cmd *cmds)
{
	t_cmd	*curr;
	int		cmd_num;

	if (!cmds)
		return ;
	curr = cmds;
	cmd_num = 0;
	while (curr)
	{
		printf("Command %d:\n", cmd_num++);
		print_argv(curr);
		if (curr->redirs)
			printf("  redirs: (TODO: print redirections)\n");
		curr = curr->next;
		if (curr)
			printf("  | (pipe to next command)\n");
	}
}

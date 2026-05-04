/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_builder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 09:01:08 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/05 16:13:22 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	fill_argv(t_cmd *cmd, t_token **curr, int word_count)
{
	int	i;

	cmd->argv = allocate_argv(word_count);
	if (!cmd->argv)
		return (0);
	i = 0;
	while (*curr && (*curr)->type != TOK_PIPE)
	{
		if ((*curr)->type == TOK_WORD)
		{
			if (!process_word_token(cmd, curr, &i))
				return (0);
		}
		else if ((*curr)->type >= TOK_REDIR_IN
			&& (*curr)->type <= TOK_REDIR_HDOC)
		{
			if (!process_redir_token(cmd, curr))
				return (0);
		}
		else
			*curr = (*curr)->next;
	}
	cmd->argv[i] = NULL;
	return (1);
}

/* Build single command from tokens until pipe or end
 * Consumes tokens from list (advances pointer)
 * Returns command structure or NULL on error */
t_cmd	*build_cmd_from_tokens(t_token **tokens)
{
	t_cmd	*cmd;
	int		word_count;

	word_count = count_words_until_pipe(*tokens);
	cmd = create_cmd();
	if (!cmd)
		return (NULL);
	if (!fill_argv(cmd, tokens, word_count))
	{
		free_cmds(&cmd);
		return (NULL);
	}
	if (*tokens && (*tokens)->type == TOK_PIPE)
		*tokens = (*tokens)->next;
	return (cmd);
}

/* Build all commands from token list (handles pipes)
 * Creates linked list of commands separated by pipes
 * Returns head of command list or NULL on error */
t_cmd	*build_all_cmds(t_token *tokens)
{
	t_cmd	*cmds;
	t_cmd	*new_cmd;
	t_token	*curr;

	cmds = NULL;
	curr = tokens;
	while (curr)
	{
		new_cmd = build_cmd_from_tokens(&curr);
		if (!new_cmd)
		{
			free_cmds(&cmds);
			return (NULL);
		}
		add_cmd_back(&cmds, new_cmd);
	}
	return (cmds);
}

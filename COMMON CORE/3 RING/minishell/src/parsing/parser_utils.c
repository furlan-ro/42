/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 11:01:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/11 16:05:47 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Count number of WORD tokens until pipe (skips redirection targets)
 * Used to allocate correct argv array size for command */
int	count_words_until_pipe(t_token *tokens)
{
	int		count;
	t_token	*curr;

	count = 0;
	curr = tokens;
	while (curr && curr->type != TOK_PIPE)
	{
		if (curr->type == TOK_WORD)
			count++;
		else if (curr->type >= TOK_REDIR_IN && curr->type <= TOK_REDIR_HDOC)
			curr = curr->next;
		curr = curr->next;
	}
	return (count);
}

int	validate_syntax(t_token *tokens)
{
	t_token	*curr;

	if (!tokens)
		return (1);
	if (tokens->type == TOK_PIPE)
		return (0);
	curr = tokens;
	while (curr)
	{
		if (curr->type == TOK_PIPE && (!curr->next
				|| curr->next->type == TOK_PIPE))
			return (0);
		if (curr->type >= TOK_REDIR_IN && curr->type <= TOK_REDIR_HDOC)
		{
			if (!curr->next || curr->next->type != TOK_WORD)
				return (0);
		}
		curr = curr->next;
	}
	return (1);
}

/* Create and initialize empty command structure
 * Allocates memory and sets all fields to NULL */
t_cmd	*create_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->argv = NULL;
	cmd->redirs = NULL;
	cmd->next = NULL;
	return (cmd);
}

/* Add command to end of command linked list */
void	add_cmd_back(t_cmd **head, t_cmd *new_cmd)
{
	t_cmd	*curr;

	if (!new_cmd)
		return ;
	if (!*head)
	{
		*head = new_cmd;
		return ;
	}
	curr = *head;
	while (curr->next)
		curr = curr->next;
	curr->next = new_cmd;
}

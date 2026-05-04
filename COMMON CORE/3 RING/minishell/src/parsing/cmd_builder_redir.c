/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_builder_redir.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:10:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/10/28 16:17:29 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static t_redir	*create_redir(t_redir_type type, char *target)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = type;
	redir->target = ft_strdup(target);
	if (!redir->target)
	{
		free(redir);
		return (NULL);
	}
	redir->next = NULL;
	return (redir);
}

void	add_redir_back(t_redir **head, t_redir *new_redir)
{
	t_redir	*curr;

	if (!*head)
	{
		*head = new_redir;
		return ;
	}
	curr = *head;
	while (curr->next)
		curr = curr->next;
	curr->next = new_redir;
}

int	process_redir_token(t_cmd *cmd, t_token **curr)
{
	t_redir_type	type;
	t_redir			*redir;

	if (!(*curr)->next || (*curr)->next->type != TOK_WORD)
		return (0);
	if ((*curr)->type == TOK_REDIR_IN)
		type = R_IN;
	else if ((*curr)->type == TOK_REDIR_OUT)
		type = R_OUT;
	else if ((*curr)->type == TOK_REDIR_APP)
		type = R_APP;
	else if ((*curr)->type == TOK_REDIR_HDOC)
		type = R_HDOC;
	else
		type = R_IN;
	redir = create_redir(type, (*curr)->next->value);
	if (!redir)
		return (0);
	add_redir_back(&cmd->redirs, redir);
	*curr = (*curr)->next->next;
	return (1);
}

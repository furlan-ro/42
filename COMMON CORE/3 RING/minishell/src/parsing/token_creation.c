/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_creation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 08:07:11 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/10/24 16:34:56 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Create a new token with given type and value (allocates memory) */
t_token	*create_token(t_token_type type, char *value)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		return (NULL);
	token->type = type;
	token->value = value;
	token->next = NULL;
	return (token);
}

/* Add a token to the end of the token linked list */
void	add_token_at_end_of_stack(t_token **head, t_token *new_token)
{
	t_token	*curr;

	if (!new_token)
		return ;
	if (!*head)
	{
		*head = new_token;
		return ;
	}
	curr = *head;
	while (curr->next)
		curr = curr->next;
	curr->next = new_token;
}
/* Identify redirection type (< << > >>) and set length */

static t_token_type	get_redir_type(const char *str, int *len)
{
	if (str[0] == '<' && str[1] == '<')
	{
		*len = 2;
		return (TOK_REDIR_HDOC);
	}
	if (str[0] == '<')
	{
		*len = 1;
		return (TOK_REDIR_IN);
	}
	if (str[0] == '>' && str[1] == '>')
	{
		*len = 2;
		return (TOK_REDIR_APP);
	}
	if (str[0] == '>')
	{
		*len = 1;
		return (TOK_REDIR_OUT);
	}
	return (TOK_WORD);
}
/* Identify operator type (pipe or redirection) and set its length */

t_token_type	get_operator_type(const char *str, int *len)
{
	if (str[0] == '|')
	{
		*len = 1;
		return (TOK_PIPE);
	}
	return (get_redir_type(str, len));
}

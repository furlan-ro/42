/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 10:00:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/10/28 16:24:53 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	free_argv(char **argv)
{
	int	i;

	if (!argv)
		return ;
	i = 0;
	while (argv[i])
	{
		free(argv[i]);
		i++;
	}
	free(argv);
}

static void	free_redirs(t_redir *redirs)
{
	t_redir	*curr;
	t_redir	*next;

	if (!redirs)
		return ;
	curr = redirs;
	while (curr)
	{
		next = curr->next;
		if (curr->target)
			free(curr->target);
		free(curr);
		curr = next;
	}
}

void	free_cmds(t_cmd **cmds)
{
	t_cmd	*curr;
	t_cmd	*next;

	if (!cmds || !*cmds)
		return ;
	curr = *cmds;
	while (curr)
	{
		next = curr->next;
		free_redirs(curr->redirs);
		free_argv(curr->argv);
		free(curr);
		curr = next;
	}
	*cmds = NULL;
}

void	free_tokens(t_token **tokens)
{
	t_token	*curr;
	t_token	*next;

	if (!tokens || !*tokens)
		return ;
	curr = *tokens;
	while (curr)
	{
		next = curr->next;
		if (curr->value)
			free(curr->value);
		free(curr);
		curr = next;
	}
	*tokens = NULL;
}

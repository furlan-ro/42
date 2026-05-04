/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_builder_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 15:00:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/05 16:13:22 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	**allocate_argv(int word_count)
{
	char	**argv;

	argv = malloc(sizeof(char *) * (word_count + 1));
	if (!argv)
		return (NULL);
	argv[word_count] = NULL;
	return (argv);
}

int	process_word_token(t_cmd *cmd, t_token **curr, int *i)
{
	if ((*curr)->value && (*curr)->value[0] == '\0')
	{
		*curr = (*curr)->next;
		return (1);
	}
	cmd->argv[*i] = ft_strdup((*curr)->value);
	if (!cmd->argv[*i])
		return (0);
	(*i)++;
	*curr = (*curr)->next;
	return (1);
}

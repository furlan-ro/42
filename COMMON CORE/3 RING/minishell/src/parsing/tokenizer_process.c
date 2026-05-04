/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_process.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 10:57:03 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/11 16:05:47 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	process_token(const char *input, int *i, t_token **tokens, char **env)
{
	if (is_whitespace(input[*i]))
	{
		(*i)++;
		return (1);
	}
	if (is_operator(input[*i]))
		return (process_operator(input, i, tokens, env));
	return (process_word_complete(input, i, tokens, env));
}

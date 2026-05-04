/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_extract_quoted.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 15:25:39 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/10/29 15:30:46 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	find_closing_quote(const char *str, char quote)
{
	int	i;

	i = 1;
	while (str[i] && str[i] != quote)
	{
		if (quote == '"' && str[i] == '\\' && str[i + 1])
			i += 2;
		else
			i++;
	}
	if (str[i] != quote)
		return (-1);
	return (i);
}

static void	copy_quoted_content(char *word, const char *str, int len, char q)
{
	int	i;
	int	j;

	i = 1;
	j = 0;
	while (i < len - 1)
	{
		if (q == '"' && str[i] == '\\' && str[i + 1])
		{
			word[j++] = 0x01;
			word[j++] = str[i + 1];
			i += 2;
		}
		else
		{
			word[j++] = str[i];
			i++;
		}
	}
	word[j] = '\0';
}

char	*extract_quoted(const char *str, int *len)
{
	char	quote;
	int		close_pos;
	char	*word;

	quote = str[0];
	close_pos = find_closing_quote(str, quote);
	if (close_pos < 0)
		return (NULL);
	*len = close_pos + 1;
	word = malloc(close_pos);
	if (!word)
		return (NULL);
	copy_quoted_content(word, str, *len, quote);
	return (word);
}

char	*extract_and_expand_quoted(const char *str, int *len, char **env)
{
	char	*content;
	char	*expanded;
	char	quote;

	quote = str[0];
	content = extract_quoted(str, len);
	if (!content)
		return (NULL);
	if (quote == '"')
		expanded = expand_variables(content, env);
	else
		expanded = ft_strdup(content);
	free(content);
	return (expanded);
}

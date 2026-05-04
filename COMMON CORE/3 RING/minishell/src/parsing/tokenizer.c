/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 23:00:10 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/10 08:42:13 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Process an operator token (pipe or redirection)
 * Creates token with operator type and adds to token list
 * Advances index i by operator length (1 or 2) */
int	process_operator(const char *input, int *i, t_token **tokens,
		char **env)
{
	int				len;
	t_token_type	type;
	char			*value;
	t_token			*token;

	(void)env;
	type = get_operator_type(&input[*i], &len);
	value = malloc(len + 1);
	if (!value)
		return (0);
	value[0] = input[*i];
	if (len == 2)
		value[1] = input[*i + 1];
	value[len] = '\0';
	token = create_token(type, value);
	if (!token)
	{
		free(value);
		return (0);
	}
	add_token_at_end_of_stack(tokens, token);
	*i += len;
	return (1);
}

/* Append a string part to the accumulated word value */
static char	*append_part(char *word, char *part)
{
	char	*result;

	if (!part)
		return (word);
	if (!word)
		return (part);
	result = ft_strjoin(word, part);
	free(word);
	free(part);
	return (result);
}

/* Extract either a quoted string or a word and expand variables */
static char	*extract_part(const char *input, int *len, char **env)
{
	char	*part;
	char	*expanded;

	if (is_quote(*input))
		return (extract_and_expand_quoted(input, len, env));
	part = extract_word(input, len);
	if (!part)
		return (NULL);
	expanded = expand_variables(part, env);
	free(part);
	return (expanded);
}

/* Process a complete word (may include quotes and unquoted parts)
 * Continues until whitespace or operator is found
 * Advances index i by total length */
int	process_word_complete(const char *input, int *i, t_token **tokens,
		char **env)
{
	char	*word;
	char	*part;
	int		len;
	t_token	*token;

	word = NULL;
	while (input[*i] && !is_whitespace(input[*i]) && !is_operator(input[*i]))
	{
		part = extract_part(&input[*i], &len, env);
		if (!part)
			return (free(word), 0);
		word = append_part(word, part);
		if (!word)
			return (0);
		*i += len;
	}
	if (!word)
		word = ft_strdup("");
	if (!word)
		return (0);
	token = create_token(TOK_WORD, word);
	if (!token)
		return (free(word), 0);
	add_token_at_end_of_stack(tokens, token);
	return (1);
}

/*
** Main tokenizer function: converts input string into token linked list
** Returns head of token list, or NULL on error (frees tokens on failure)
*/

t_token	*tokenize(const char *input, char **env)
{
	t_token	*tokens;
	int		i;

	tokens = NULL;
	i = 0;
	while (input[i])
	{
		if (!process_token(input, &i, &tokens, env))
		{
			free_tokens(&tokens);
			return (NULL);
		}
	}
	return (tokens);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 08:07:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/10/23 11:18:52 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* Check if character is a whitespace (space, tab, newline, carriage return) */
int	is_whitespace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

/* Check if character is a quote (single or double) */
int	is_quote(char c)
{
	return (c == '\'' || c == '"');
}

/* Check if character is an operator (pipe or redirection) */
int	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

/* Check if character is special (whitespace, quote, operator or null) */
int	is_special_char(char c)
{
	return (is_whitespace(c) || is_quote(c) || is_operator(c) || c == '\0');
}

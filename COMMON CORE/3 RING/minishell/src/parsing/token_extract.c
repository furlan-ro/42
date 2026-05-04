/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_extract.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 10:05:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/10/29 15:30:43 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	count_word_len(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\\' && str[i + 1])
			i += 2;
		else if (is_special_char(str[i]))
			break ;
		else
			i++;
	}
	return (i);
}

static void	copy_with_escapes(char *word, const char *str, int len)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (j < len)
	{
		if (str[j] == '\\' && str[j + 1])
		{
			word[i++] = 0x01;
			word[i++] = str[j + 1];
			j += 2;
		}
		else
		{
			word[i++] = str[j];
			j++;
		}
	}
	word[i] = '\0';
}

char	*extract_word(const char *str, int *len)
{
	char	*word;

	*len = count_word_len(str);
	word = malloc(*len + 1);
	if (!word)
		return (NULL);
	copy_with_escapes(word, str, *len);
	return (word);
}

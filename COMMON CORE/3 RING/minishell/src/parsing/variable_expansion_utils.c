/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variable_expansion_utils.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 16:33:34 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/05 16:04:57 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*process_variable(char *str, int *pos, char **env)
{
	char	*var_name;
	char	*var_value;
	int		name_len;

	if (str[*pos] != '$')
		return (NULL);
	(*pos)++;
	if (!str[*pos] || str[*pos] == ' ' || str[*pos] == '\t')
		return (ft_strdup("$"));
	name_len = get_var_name_len(&str[*pos]);
	if (name_len == 0)
		return (ft_strdup("$"));
	var_name = extract_var_name(str, *pos, name_len);
	if (!var_name)
		return (NULL);
	var_value = get_var_value(var_name, env);
	free(var_name);
	*pos += name_len;
	return (var_value);
}

static char	*replace_variable_in_string(char *str, int start, char **env)
{
	char	*var_value;
	char	*new_str;
	int		end;

	end = start;
	var_value = process_variable(str, &end, env);
	if (!var_value)
		return (ft_strdup(str));
	new_str = build_result(str, var_value, start, end);
	free(var_value);
	return (new_str);
}

static char	*expand_all_variables(char *str, char **env)
{
	char	*result;
	char	*temp;
	int		i;

	result = ft_strdup(str);
	if (!result)
		return (NULL);
	i = 0;
	while (result[i])
	{
		i = find_next_dollar(result, i);
		if (result[i] == '$')
		{
			temp = replace_variable_in_string(result, i, env);
			free(result);
			result = temp;
			if (!result)
				return (NULL);
			i++;
		}
	}
	return (result);
}

static void	remove_escape_markers(char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == 0x01)
			i++;
		else
		{
			str[j] = str[i];
			i++;
			j++;
		}
	}
	str[j] = '\0';
}

char	*expand_variables(char *str, char **env)
{
	char	*result;

	if (!str)
		return (NULL);
	result = expand_all_variables(str, env);
	if (result)
		remove_escape_markers(result);
	return (result);
}

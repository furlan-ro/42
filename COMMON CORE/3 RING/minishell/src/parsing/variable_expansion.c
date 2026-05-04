/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variable_expansion.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 16:28:35 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/10/29 10:41:04 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_var_value(char *var_name, char **env)
{
	int		index;
	char	*temp;

	if (ft_strcmp(var_name, "?") == 0)
		return (get_exit_status(env));
	index = find_env_var_index(env, var_name);
	if (index < 0)
		return (ft_strdup(""));
	temp = ft_strchr(env[index], '=');
	if (!temp)
		return (ft_strdup(""));
	return (ft_strdup(temp + 1));
}

int	get_var_name_len(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '?')
		return (1);
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;
	return (i);
}

char	*extract_var_name(char *str, int start, int len)
{
	char	*var_name;
	int		i;

	var_name = malloc(len + 1);
	if (!var_name)
		return (NULL);
	i = 0;
	while (i < len)
	{
		var_name[i] = str[start + i];
		i++;
	}
	var_name[i] = '\0';
	return (var_name);
}

int	find_next_dollar(char *str, int start)
{
	int	i;

	i = start;
	while (str[i])
	{
		if (str[i] == 0x01)
		{
			i += 2;
			continue ;
		}
		if (str[i] == '$')
			break ;
		i++;
	}
	return (i);
}

char	*build_result(char *orig, char *replacement, int start, int end)
{
	char	*result;
	int		total_len;
	int		i;
	int		j;

	total_len = ft_strlen(orig) - (end - start) + ft_strlen(replacement);
	result = malloc(total_len + 1);
	if (!result)
		return (NULL);
	i = 0;
	while (i < start)
	{
		result[i] = orig[i];
		i++;
	}
	j = 0;
	while (replacement[j])
		result[i++] = replacement[j++];
	j = end;
	while (orig[j])
		result[i++] = orig[j++];
	result[i] = '\0';
	return (result);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_helpers.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 10:56:39 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/11/10 10:56:42 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	execute_pipeline(t_cmd *cmds, char **env)
{
	int	status;
	int	num_cmds;

	num_cmds = count_commands(cmds);
	if (num_cmds == 1 && !cmds->redirs)
	{
		status = execute_command(cmds->argv, env);
		return (status);
	}
	return (execute_multi_cmd_pipeline(cmds, env));
}

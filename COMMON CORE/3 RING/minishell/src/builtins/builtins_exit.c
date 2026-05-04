/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_exit.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 15:23:52 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/11 16:08:11 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	builtin_exit(char **args, char **env)
{
	int	exit_code;

	exit_code = 0;
	printf("exit\n");
	if (args[1])
	{
		if (!is_numeric_string(args[1]))
		{
			ft_fprintf(stderr, "minishell: exit: %s: "
				"numeric argument required\n",
				args[1]);
			exit_code = 2;
		}
		else if (args[2])
		{
			ft_fprintf(stderr, "minishell: exit: too many arguments\n");
			return (1);
		}
		else
			exit_code = ft_atoi(args[1]);
	}
	clear_env_vars(env);
	rl_clear_history();
	exit(exit_code);
}

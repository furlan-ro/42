/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gluz-ste <gluz-ste@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 13:45:00 by gluz-ste          #+#    #+#             */
/*   Updated: 2025/10/28 14:46:06 by gluz-ste         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"
#include <fcntl.h>

static int	handle_fd_redir(char *file, int flags, int fd_target)
{
	int	fd;

	fd = open(file, flags, 0644);
	if (fd < 0)
	{
		perror(file);
		return (-1);
	}
	if (dup2(fd, fd_target) < 0)
	{
		perror("dup2");
		close(fd);
		return (-1);
	}
	close(fd);
	return (0);
}

static void	read_heredoc_lines(int write_fd, char *delimiter)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line || ft_strcmp(line, delimiter) == 0)
		{
			free(line);
			break ;
		}
		write(write_fd, line, ft_strlen(line));
		write(write_fd, "\n", 1);
		free(line);
	}
}

static int	handle_heredoc(char *delimiter)
{
	int		pipefd[2];

	if (pipe(pipefd) < 0)
	{
		perror("pipe");
		return (-1);
	}
	read_heredoc_lines(pipefd[1], delimiter);
	close(pipefd[1]);
	if (dup2(pipefd[0], STDIN_FILENO) < 0)
	{
		perror("dup2");
		close(pipefd[0]);
		return (-1);
	}
	close(pipefd[0]);
	return (0);
}

static int	process_redir(t_redir *redir)
{
	int	flags;

	if (redir->type == R_IN)
		return (handle_fd_redir(redir->target, O_RDONLY, STDIN_FILENO));
	else if (redir->type == R_OUT)
	{
		flags = O_WRONLY | O_CREAT | O_TRUNC;
		return (handle_fd_redir(redir->target, flags, STDOUT_FILENO));
	}
	else if (redir->type == R_APP)
	{
		flags = O_WRONLY | O_CREAT | O_APPEND;
		return (handle_fd_redir(redir->target, flags, STDOUT_FILENO));
	}
	else if (redir->type == R_HDOC)
		return (handle_heredoc(redir->target));
	return (0);
}

int	apply_redirections(t_redir *redirs)
{
	t_redir	*curr;

	if (!redirs)
		return (0);
	curr = redirs;
	while (curr)
	{
		if (process_redir(curr) < 0)
			return (-1);
		curr = curr->next;
	}
	return (0);
}

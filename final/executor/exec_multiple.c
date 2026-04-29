/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_multiple.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 03:58:25 by anisabel          #+#    #+#             */
/*   Updated: 2026/04/28 01:46:07 by anisabel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	process_heredocs(t_commands *cmd, t_env *env)
{
	t_redir	*redir;

	while (cmd)
	{
		redir = cmd->redir;
		while (redir)
		{
			if (redir->type == REDIR_IN2 && !redir->processed)
			{
				if (redir_heredoc(redir, env) != 0)
					return (1);
				redir->processed = 1;
			}
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	return (0);
}

static void	cleanup_pipe_fds(int *prev_fd, int fd[2], t_commands *cmd)
{
	if (*prev_fd != -1)
	{
		close(*prev_fd);
		*prev_fd = -1;
	}
	if (cmd->next)
	{
		close(fd[1]);
		*prev_fd = fd[0];
	}
}

static int	wait_for_all_processes(pid_t last_pid, int *status)
{
	setup_exec_signals();
	waitpid(last_pid, status, 0);
	while (wait(NULL) > 0)
		;
	restore_main_signals();
	return (exit_status(*status));
}

int	execute_multiple_commands(t_commands *cmd, t_env **env)
{
	int		fd[2];
	int		prev_fd;
	int		status;
	pid_t	pid;
	pid_t	last_pid;

	if (process_heredocs(cmd, *env) != 0)
		return (1);
	prev_fd = -1;
	last_pid = -1;
	while (cmd)
	{
		if (cmd->next && pipe(fd) < 0)
			return (perror("pipe"), 1);
		pid = fork();
		if (pid < 0)
			return (perror("fork"), 1);
		if (pid == 0)
			execute_child(cmd, *env, prev_fd, fd);
		last_pid = pid;
		cleanup_pipe_fds(&prev_fd, fd, cmd);
		cmd = cmd->next;
	}
	return (wait_for_all_processes(last_pid, &status));
}

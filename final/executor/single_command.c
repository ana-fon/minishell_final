/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_command.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:22 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 15:54:19 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	execute_single_command(t_commands *cmd, t_env **env)
{
	pid_t	pid;
	int		status;

	if (!cmd || !cmd->arg || !cmd->arg[0])
		return (0);
	if (is_builtin(cmd->arg[0]) && is_parent_builtin(cmd->arg[0]))
		return (execute_builtin_parent(cmd, env));
	pid = fork();
	if (pid < 0)
		return (perror("fork"), 1);
	if (pid == 0)
	{
		setup_child_signals();
		if (apply_redirections(cmd->redir, *env))
			exit(1);
		if (is_builtin(cmd->arg[0]))
		{
			status = builtin_dispatch(cmd, env);
			exit(status);
		}
		execute_external(cmd, *env);
		exit (0);
	}
	waitpid(pid, &status, 0);
	return (exit_status(status));
}

int	execute_builtin_parent(t_commands *cmd, t_env **env)
{
	int	saved_in;
	int	saved_out;
	int	status;

	saved_in = dup(STDIN_FILENO);
	saved_out = dup(STDOUT_FILENO);
	if (saved_in < 0 || saved_out < 0)
		return (1);
	if (apply_redirections(cmd->redir, *env))
	{
		dup2(saved_in, STDIN_FILENO);
		dup2(saved_out, STDOUT_FILENO);
		close(saved_in);
		close(saved_out);
		return (1);
	}
	status = builtin_dispatch(cmd, env);
	dup2(saved_in, STDIN_FILENO);
	dup2(saved_out, STDOUT_FILENO);
	close(saved_in);
	close(saved_out);
	return (status);
}

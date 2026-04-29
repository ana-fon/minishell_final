/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 03:58:25 by anisabel          #+#    #+#             */
/*   Updated: 2026/04/28 01:46:07 by anisabel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>

static void	print_exec_error(char *path)
{
	struct stat	st;

	if (errno == EACCES || errno == EPERM)
	{
		if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
		{
			ft_putstr_fd("minishell: ", STDERR_FILENO);
			ft_putstr_fd(path, STDERR_FILENO);
			ft_putstr_fd(": Is a directory\n", STDERR_FILENO);
		}
		else
			perror(path);
	}
	else
		perror(path);
}

static void	handle_cmd_not_found(char *cmd_arg, char **envp)
{
	if (ft_strchr(cmd_arg, '/') && errno == ENOENT)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(cmd_arg, STDERR_FILENO);
		ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
	}
	else
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(cmd_arg, STDERR_FILENO);
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
	}
	free_array(envp);
	exit(127);
}

int	execute_external(t_commands *cmd, t_env *env)
{
	char	**envp;
	char	*path;

	envp = create_env_array(env);
	if (!envp)
		exit(1);
	path = get_command_path(cmd->arg[0], env);
	if (!path)
		handle_cmd_not_found(cmd->arg[0], envp);
	execve(path, cmd->arg, envp);
	print_exec_error(path);
	free(path);
	free_array(envp);
	exit(126);
}

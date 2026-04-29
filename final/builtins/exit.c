/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:37:24 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/28 12:13:45 by anisabel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	is_numeric(char *str)
{
	int	i;

	if (!str || !*str)
		return (false);
	i = 0;
	if (str[0] == '+' || str[0] == '-')
		i = 1;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (false);
		i++;
	}
	return (true);
}

int	builtin_exit(t_commands *cmd, t_env **env)
{
	int	exit_code;

	if (!cmd->arg[1])
		exit_code = 0;
	else if (cmd->arg[2])
		return (ft_putstr_fd("exit: too many arguments\n", STDERR_FILENO), 1);
	else if (!is_numeric(cmd->arg[1]))
	{
		ft_putstr_fd("exit: ", STDERR_FILENO);
		ft_putstr_fd(cmd->arg[1], STDERR_FILENO);
		ft_putstr_fd(": numeric argument required\n", STDERR_FILENO);
		exit_code = 2;
	}
	else
		exit_code = ft_atoi(cmd->arg[1]);
	g_last_status = exit_code;
	ft_putstr_fd("exit\n", STDOUT_FILENO);
	if (env && *env)
	{
		clear_env(*env);
		*env = NULL;
	}
	return (-1);
}

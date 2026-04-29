/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:36:12 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 15:36:18 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_last_status;

void	minishell(char **envp)
{
	char		*line;
	t_env		*env;
	t_commands	*commands;
	int			status;

	init_env(&env, envp);
	g_last_status = 0;
	while (1)
	{
		setup_main_signals();
		line = readline(">minishell$ ");
		if (!line)
		{
			clear_env(env);
			ft_printf("exit\n");
			break ;
		}
		if (line && line[0])
			add_history(line);
		remove_extra_spaces(&line);
		commands = NULL;
		status = parse(line, env, &commands);
		if (!status)
		{
			free(line);
			continue ;
		}
		if (commands && commands->next)
			status = execute_multiple_commands(commands, &env);
		else if (commands)
			status = execute_single_command(commands, &env);
		if (status == -1)
		{
			free_commands(commands);
			free(line);
			clear_env(env);
			break ;
		}
		g_last_status = status;
		if (commands)
			free_commands(commands);
		free(line);
	}
}

int	main(int ac, char **av, char **envp)
{
	(void)av;
	if (ac != 1)
	{
		ft_putstr_fd("Too many arguments, use './minishell' \
        to start.\n", STDERR_FILENO);
		return (1);
	}
	minishell(envp);
	return (g_last_status);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 11:41:42 by anisabel          #+#    #+#             */
/*   Updated: 2026/04/27 18:02:12 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	check_input(char *line, t_env *env)
{
	if (!line)
	{
		clear_env(env);
		printf ("exit\n");
		return (false);
	}
	if (!line[0])
		return (false);
	if (!closed_quotes(line))
		return (false);
	tab_to_space(line);
	if (empty_line(line))
		return (false);
	if (!check_redirections_pipes(line))
		return (false);
	return (true);
}

t_commands	*create_command_list(char *cmd, t_env *env)
{
	int			i;
	char		**commands_split;
	t_commands	*commands;
	t_commands	*current;

	i = 0;
	commands_split = split_commands(cmd);
	if (!commands_split)
		return (NULL);
	while (commands_split[i])
		trim_spaces(&commands_split[i++]);
	commands = create_command(commands_split[0], env);
	current = commands;
	i = 0;
	while (commands_split[++i])
	{
		current->next = create_command(commands_split[i], env);
		current = current->next;
	}
	return (free_array(commands_split), commands);
}

bool	parse(char *command_line, t_env *env, t_commands **commands)
{
	if (!check_input(command_line, env))
		return (false);
	if (!command_line || !command_line[0])
		return (false);
	*commands = create_command_list(command_line, env);
	return (true);
}

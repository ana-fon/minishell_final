/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:37:17 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 15:44:26 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	after_flag(char **array)
{
	int	i;
	int	j;

	i = 1;
	while (array[i])
	{
		if (array[i][0] == '-' && array[i][1] == 'n')
		{
			j = 2;
			while (array[i][j] == 'n')
				j++;
			if (array[i][j])
				break ;
		}
		else
			break ;
		i++;
	}
	return (i);
}

int	builtin_echo(t_commands *cmd)
{
	int		i;
	bool	has_flag;

	if (!cmd->arg[1])
		return (ft_printf("\n"), 0);
	has_flag = false;
	i = after_flag(cmd->arg);
	if (i > 1)
		has_flag = true;
	while (cmd->arg[i])
	{
		if (cmd->arg[i][0])
			ft_printf("%s", cmd->arg[i]);
		if (cmd->arg[i + 1])
			ft_printf(" ");
		i++;
	}
	if (!has_flag)
		ft_printf("\n");
	return (0);
}

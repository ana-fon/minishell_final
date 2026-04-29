/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:37:38 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 15:46:33 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	builtin_pwd(t_commands *cmd)
{
	char	cwd[PATH_SIZE];

	(void)cmd;
	if (!getcwd(cwd, PATH_SIZE))
		return (ft_printf("getcwd error \n"), 1);
	ft_printf("%s\n", cwd);
	return (0);
}

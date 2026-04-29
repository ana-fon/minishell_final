/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_access.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:13 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:09:04 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	check_access(char *command_path)
{
	struct stat	st;

	if (stat(command_path, &st) == 0 && S_ISDIR(st.st_mode))
		return (false);
	if (access(command_path, X_OK) == 0)
		return (true);
	return (false);
}

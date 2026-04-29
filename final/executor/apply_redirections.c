/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply_redirections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:04 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:07:35 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	apply_single_redir(t_redir *redir, t_env *env)
{
	int	status;

	status = 0;
	if (redir->type == REDIR_IN)
		status = redir_in(redir);
	else if (redir->type == REDIR_OUT)
		status = redir_out(redir);
	else if (redir->type == REDIR_OUT2)
		status = redir_append(redir);
	else if (redir->type == REDIR_IN2)
	{
		if (!redir->processed)
			status = redir_heredoc(redir, env);
	}
	return (status);
}

int	apply_redirections(t_redir *redir, t_env *env)
{
	while (redir)
	{
		if (apply_single_redir(redir, env) != 0)
			return (1);
		redir = redir->next;
	}
	return (0);
}

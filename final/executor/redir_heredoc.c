/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_heredoc.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:04 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:07:35 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	redir_heredoc(t_redir *redir, t_env *env)
{
	t_heredoc_ctx	ctx;
	int				result;

	if (pipe(ctx.pipefd) < 0)
		return (perror("pipe"), 1);
	init_heredoc_ctx(&ctx, redir);
	while (1)
	{
		result = process_heredoc_line(&ctx, env);
		if (result == -1)
			break ;
		if (result == 1)
			break ;
	}
	if (!ctx.matched)
		print_heredoc_warning(&ctx);
	free(ctx.delimiter);
	return (setup_heredoc_input(&ctx));
}

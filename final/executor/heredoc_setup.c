/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_setup.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:04 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:07:35 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	setup_heredoc_input(t_heredoc_ctx *ctx)
{
	close(ctx->pipefd[1]);
	if (dup2(ctx->pipefd[0], STDIN_FILENO) < 0)
	{
		close(ctx->pipefd[0]);
		perror("dup2");
		return (1);
	}
	close(ctx->pipefd[0]);
	return (0);
}

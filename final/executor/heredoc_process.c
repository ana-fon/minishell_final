/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_process.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:04 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:07:35 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_delimiter_match(char *line, t_heredoc_ctx *ctx)
{
	if (ft_strncmp(line, ctx->delimiter, ctx->delim_len) == 0
		&& line[ctx->delim_len] == '\0')
	{
		ctx->matched = 1;
		return (1);
	}
	return (0);
}

void	write_heredoc_line(char *line, t_heredoc_ctx *ctx, t_env *env)
{
	char	*expanded;

	if (ctx->expand && env)
	{
		expanded = expand_variables(line, env);
		if (expanded)
		{
			ft_putstr_fd(expanded, ctx->pipefd[1]);
			ft_putstr_fd("\n", ctx->pipefd[1]);
			free(expanded);
		}
		else
			ft_putstr_fd("\n", ctx->pipefd[1]);
	}
	else
	{
		ft_putstr_fd(line, ctx->pipefd[1]);
		ft_putstr_fd("\n", ctx->pipefd[1]);
	}
}

int	process_heredoc_line(t_heredoc_ctx *ctx, t_env *env)
{
	char	*line;

	if (isatty(STDIN_FILENO))
		write(1, "> ", 2);
	line = get_next_line(STDIN_FILENO);
	if (!line || line[0] == '\0')
	{
		free(line);
		return (-1);
	}
	if (ft_strlen(line) > 0 && line[ft_strlen(line) - 1] == '\n')
		line[ft_strlen(line) - 1] = '\0';
	if (check_delimiter_match(line, ctx))
	{
		free(line);
		return (1);
	}
	write_heredoc_line(line, ctx, env);
	free(line);
	return (0);
}

void	print_heredoc_warning(t_heredoc_ctx *ctx)
{
	ft_putstr_fd("minishell: warning: here-document ", STDERR_FILENO);
	ft_putstr_fd("delimited by end-of-file (wanted `", STDERR_FILENO);
	ft_putstr_fd(ctx->delimiter, STDERR_FILENO);
	ft_putstr_fd("')\n", STDERR_FILENO);
}

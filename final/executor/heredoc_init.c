/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:04 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:07:35 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	is_quoted(char *delimiter)
{
	int	i;

	i = 0;
	if (delimiter[i] == '"' || delimiter[i] == '\'')
		return (1);
	while (delimiter[i])
	{
		if (delimiter[i] == '\\')
			return (1);
		i++;
	}
	return (0);
}

static char	*get_delimiter(char *delimiter)
{
	t_var	v;
	char	*result;

	v.i = 0;
	v.j = 0;
	if (!delimiter || delimiter[0] != '"')
		return (ft_strdup(delimiter));
	result = malloc(ft_strlen(delimiter) + 1);
	if (!result)
		return (ft_strdup(delimiter));
	v.i = 1;
	while (delimiter[v.i] && delimiter[v.i] != '"')
		result[v.j++] = delimiter[v.i++];
	result[v.j] = '\0';
	return (result);
}

void	init_heredoc_ctx(t_heredoc_ctx *ctx, t_redir *redir)
{
	ctx->delimiter = get_delimiter(redir->content);
	ctx->delim_len = ft_strlen(ctx->delimiter);
	ctx->expand = !is_quoted(redir->content);
	ctx->matched = 0;
}

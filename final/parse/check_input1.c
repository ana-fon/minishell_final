/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_input1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/28 02:22:04 by anisabel          #+#    #+#             */
/*   Updated: 2026/04/28 12:29:47 by anisabel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

bool	is_all_redir(char *line)
{
	int		i;
	bool	has_redir;

	i = 0;
	has_redir = false;
	while (line[i])
	{
		if (!is_in_quotes(line, i) && line[i] != ' ')
		{
			if (line[i] != '<' && line[i] != '>')
				return (false);
			has_redir = true;
		}
		i++;
	}
	if (has_redir)
	{
		ft_putstr_fd("minishell: syntax error near unexpected \
			token 'newline'\n", STDERR_FILENO);
		g_last_status = 2;
		return (true);
	}
	return (false);
}

bool	is_all_pipe(char *line)
{
	int		i;
	bool	has_pipe;

	i = 0;
	has_pipe = false;
	while (line[i])
	{
		if (!is_in_quotes(line, i) && line[i] != ' ')
		{
			if (line[i] != '|')
				return (false);
			has_pipe = true;
		}
		i++;
	}
	if (has_pipe)
	{
		ft_putstr_fd("minishell: syntax error near \
			unexpected token '|'\n", STDERR_FILENO);
		g_last_status = 2;
		return (true);
	}
	return (false);
}

static bool	check_redir(char *line, int i, int len, int *c)
{
	*c = 1;
	while (line[i + *c] && line[i + *c] == line[i]
		&& !is_in_quotes(line, i + *c))
		(*c)++;
	if (*c > 2 || (line[i + *c] && line[i + *c] == '|'
			&& !is_in_quotes(line, i + *c)))
		return (ft_putstr_fd("minishell: syntax error near \
			unexpected token 'newline'\n", STDERR_FILENO),
			g_last_status = 2, false);
	if (i > 0 && line[i - 1] == '|' && !is_in_quotes(line, i - 1))
		return (ft_putstr_fd("minishell: syntax error near \
			unexpected token 'newline'\n", STDERR_FILENO),
			g_last_status = 2, false);
	if (line[i + *c] && (line[i + *c] == '>' || line[i + *c] == '<')
		&& !is_in_quotes(line, i + *c))
		return (false);
	if (i + *c >= len)
		return (ft_putstr_fd("minishell: syntax error near \
			unexpected token 'newline'\n", STDERR_FILENO),
			g_last_status = 2, false);
	return (true);
}

bool	is_redir_valid(char *line)
{
	int	i;
	int	c;
	int	len;

	len = ft_strlen(line);
	i = 0;
	while (line[i])
	{
		if (is_in_quotes(line, i))
			i++;
		else if (line[i] == '>' || line[i] == '<')
		{
			if (!check_redir(line, i, len, &c))
				return (false);
			i += c;
		}
		else
			i++;
	}
	return (true);
}

bool	check_redirections_pipes(char *line)
{
	int	len;

	len = ft_strlen(line);
	if (is_all_redir(line))
		return (false);
	if (is_all_pipe(line))
		return (false);
	if (line[len - 1] == '|' || line[0] == '|')
	{
		ft_putstr_fd("minishell: syntax error near \
			unexpected token 'newline'\n", STDERR_FILENO);
		g_last_status = 2;
		return (false);
	}
	if (!is_redir_valid(line))
		return (false);
	return (true);
}

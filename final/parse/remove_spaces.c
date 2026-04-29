/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_spaces.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:46 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:02:43 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_strlen_no_spaces(char *str)
{
	int	i;
	int	j;

	if (!str)
		return (0);
	i = 0;
	while (str[i] && str[i] == ' ')
		i++;
	j = ft_strlen(str) - 1;
	while (j >= i && str[j] == ' ')
		j--;
	if (j < i)
		return (0);
	return (j - i + 1);
}

void	trim_spaces(char **line)
{
	int		i;
	int		j;
	int		n;
	int		len;
	char	*new;

	if (!line || !*line)
		return ;
	i = 0;
	len = ft_strlen_no_spaces(*line);
	new = malloc(len + 1);
	if (!new)
		return ;
	while ((*line)[i] == ' ')
		i++;
	n = len + i;
	j = 0;
	while (i < n)
		new[j++] = (*line)[i++];
	new[j] = '\0';
	free(*line);
	*line = new;
}

void	remove_extra_spaces(char **line)
{
	int				i;
	int				j;
	char			*new;
	t_quote_status	status;

	if (!line || !*line)
		return ;
	status.in_dq = false;
	status.in_sq = false;
	i = 0;
	j = 0;
	new = malloc(ft_strlen(*line) + 1);
	if (!new)
		return ;
	while ((*line)[i])
	{
		update_quotes((*line)[i], &status);
		if ((status.in_dq || status.in_sq) && (*line)[i] == ' ')
			new[j++] = (*line)[i++];
		else if (!(status.in_dq || status.in_sq) && (*line)[i] == ' ')
		{
			if (j == 0 || new[j - 1] != ' ')
				new[j++] = (*line)[i];
			i++;
		}
		else
			new[j++] = (*line)[i++];
	}
	new[j] = '\0';
	free(*line);
	*line = new;
}

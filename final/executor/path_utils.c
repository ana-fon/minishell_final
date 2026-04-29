/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:13 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:09:04 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*join_path(char *path, char *command)
{
	char	*result;
	int		i;
	int		j;

	if (!path || !command)
		return (NULL);
	result = malloc(ft_strlen(path) + ft_strlen(command) + 2);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (path[j])
		result[i++] = path[j++];
	result[i++] = '/';
	j = 0;
	while (command[j])
		result[i++] = command[j++];
	result[i] = '\0';
	return (result);
}

char	**split_path(char *path_env)
{
	char	**paths;
	int		i;
	char	*temp;

	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		temp = ft_strjoin(paths[i], "/");
		free(paths[i]);
		paths[i] = temp;
		i++;
	}
	return (paths);
}

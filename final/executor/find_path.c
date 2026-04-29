/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:13 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:09:04 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*search_directory(DIR *dir, char *path, char *command)
{
	struct dirent	*entry;
	char			*command_path;

	entry = readdir(dir);
	while (entry)
	{
		if (ft_strcmp(entry->d_name, command) == 0)
		{
			command_path = join_path(path, command);
			closedir(dir);
			return (command_path);
		}
		entry = readdir(dir);
	}
	closedir(dir);
	return (NULL);
}

char	*find_path(char **paths, char *command)
{
	int		i;
	DIR		*dir;
	char	*result;

	i = 0;
	while (paths[i])
	{
		dir = opendir(paths[i]);
		if (!dir)
		{
			i++;
			continue ;
		}
		result = search_directory(dir, paths[i], command);
		if (result)
			return (result);
		i++;
	}
	return (NULL);
}

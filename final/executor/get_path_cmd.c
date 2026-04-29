/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:13 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:09:04 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <errno.h>

static char	*build_expanded_path(char *cwd, char *command, struct stat *st)
{
	char	*tmp;
	char	*expanded;

	tmp = ft_strjoin(cwd, "/");
	if (!tmp)
	{
		errno = ENOENT;
		return (NULL);
	}
	expanded = ft_strjoin(tmp, command);
	free(tmp);
	if (!expanded)
	{
		errno = ENOENT;
		return (NULL);
	}
	if (stat(expanded, st) == 0 && S_ISREG(st->st_mode))
	{
		if (access(expanded, X_OK) != 0)
			return (expanded);
	}
	free(expanded);
	return (NULL);
}

static char	*handle_path_command(char *command, struct stat *st, char *cwd)
{
	if (stat(command, st) == 0 && S_ISREG(st->st_mode))
	{
		if (access(command, X_OK) != 0)
			return (ft_strdup(command));
	}
	else if (stat(command, st) != 0)
	{
		if (getcwd(cwd, 1024))
			return (build_expanded_path(cwd, command, st));
		errno = ENOENT;
	}
	else if (access(command, X_OK) != 0)
	{
		errno = EACCES;
	}
	if (access(command, X_OK) == 0)
		return (ft_strdup(command));
	return (NULL);
}

static char	*search_path_env(char *command, t_env *env)
{
	char	**paths;
	char	*command_path;

	while (env && ft_strncmp("PATH", env->key, 4) != 0)
		env = env->next;
	if (!env || !env->value || !env->value[0])
		return (NULL);
	paths = ft_split(env->value, ':');
	if (!paths)
		return (NULL);
	command_path = find_path(paths, command);
	if (!command_path)
		return (free_array(paths), NULL);
	return (free_array(paths), command_path);
}

char	*get_command_path(char *command, t_env *env)
{
	struct stat	st;
	char		cwd[1024];

	if (!command)
		return (NULL);
	if (ft_strchr(command, '/'))
		return (handle_path_command(command, &st, cwd));
	return (search_path_env(command, env));
}

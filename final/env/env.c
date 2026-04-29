/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:37:55 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 15:50:13 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_env(t_env **env, char **envp)
{
	*env = NULL;
	if (!envp || !envp[0])
	{
		if (!create_env(env))
			*env = NULL;
	}
	else if (!copy_env(env, envp))
	{
		clear_env(*env);
		*env = NULL;
	}
}

int	add_var_to_env(t_env **env, char *key, char *value, int visible)
{
	t_env	*new_node;

	new_node = new_env_node(key, value, visible);
	if (!new_node)
		return (0);
	add_to_env(env, new_node);
	return (1);
}

int	create_env(t_env **env)
{
	char	temp[PATH_SIZE];
	char	*cwd;

	*env = NULL;
	cwd = getcwd(temp, PATH_SIZE);
	if (cwd && !add_var_to_env(env, "PWD", cwd, 1))
		return (clear_env(*env), 0);
	if (!add_var_to_env(env, "PATH",
			"/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin", 1))
		return (clear_env(*env), 0);
	if (!add_var_to_env(env, "SHLVL", "1", 1))
		return (clear_env(*env), 0);
	return (1);
}

static int	process_entry(t_env **env, char *entry, t_shlvl_info *info)
{
	int		equal_len;
	char	*key;
	char	*value;

	equal_len = ft_len_till_equal(entry);
	key = ft_substr(entry, 0, equal_len);
	if (!key)
		return (0);
	value = NULL;
	if (entry[equal_len] == '=')
		value = entry + equal_len + 1;
	if (ft_strcmp(key, "SHLVL") == 0 && value)
	{
		info->level = ft_atoi(entry + equal_len + 1);
		info->exists = 1;
		free(key);
		return (1);
	}
	if (!add_var_to_env(env, key, value, 1))
		return (free(key), 0);
	free(key);
	return (1);
}

int	copy_env(t_env **env, char	**envp)
{
	t_shlvl_info	info;
	char			*value;

	info.level = 0;
	info.exists = 0;
	while (*envp)
	{
		if (!process_entry(env, *envp, &info))
			return (0);
		envp++;
	}
	if (info.exists)
	{
		info.level++;
		value = ft_itoa(info.level);
		if (!value || !add_var_to_env(env, "SHLVL", value, 1))
			return (free(value), 0);
		free(value);
	}
	else if (!add_var_to_env(env, "SHLVL", "1", 1))
		return (0);
	return (1);
}

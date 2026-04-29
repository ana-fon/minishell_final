/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:37:07 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/27 18:04:14 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*ft_get_cwd(void)
{
	char	*cwd;
	char	temp[PATH_SIZE];

	if (!getcwd(temp, PATH_SIZE))
		return (NULL);
	cwd = ft_strdup(temp);
	if (!cwd)
		return (NULL);
	return (cwd);
}

static char	*get_env_value(t_env *env, char *key)
{
	int		key_len;
	t_env	*tmp;

	key_len = ft_strlen(key);
	tmp = env;
	while (tmp)
	{
		if (ft_strncmp(tmp->key, key, key_len) == 0
			&& tmp->key[key_len] == '\0')
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

static int	check_too_many_args(t_commands *cmd)
{
	if (cmd->arg[1] && cmd->arg[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", STDERR_FILENO);
		g_last_status = 1;
		return (1);
	}
	return (0);
}

static char	*get_cd_dir(t_commands *cmd, t_env *env, char *old_dir)
{
	char	*dir;

	if (!cmd->arg[1])
	{
		dir = get_env_value(env, "HOME");
		if (!dir)
		{
			ft_putstr_fd("cd: HOME not set\n", STDERR_FILENO);
			g_last_status = 1;
			free(old_dir);
			return (NULL);
		}
	}
	else
		dir = cmd->arg[1];
	return (dir);
}

static int	handle_chdir_error(char *dir, char *old_dir)
{
	ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
	ft_putstr_fd(dir, STDERR_FILENO);
	ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
	g_last_status = 1;
	free(old_dir);
	return (1);
}

int	builtin_cd(t_commands *cmd, t_env **env)
{
	char	*dir;
	char	*old_dir;

	if (check_too_many_args(cmd))
		return (1);
	old_dir = ft_get_cwd();
	if (!old_dir)
		return (1);
	dir = get_cd_dir(cmd, *env, old_dir);
	if (!dir)
		return (1);
	if (chdir(dir) != 0)
		return (handle_chdir_error(dir, old_dir));
	free(old_dir);
	return (0);
}

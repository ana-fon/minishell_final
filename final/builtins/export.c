/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:37:31 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/28 13:03:37 by anisabel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	parse_export(char *str)
{
	int	i;

	if (!str || !*str)
		return (false);
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (false);
	i = 1;
	while (str[i])
	{
		if (ft_isalnum(str[i]) || str[i] == '_')
			i++;
		else if (str[i] == '=')
			return (true);
		else if (!ft_isalnum(str[i]) && str[i] != '_')
			return (false);
		else
			i++;
	}
	return (true);
}

static void	print_err(char *arg)
{
	ft_putstr_fd("export: `", STDERR_FILENO);
	ft_putstr_fd(arg, STDERR_FILENO);
	ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
}

static void	process_arg(t_env **env, char *arg)
{
	int		eq_pos;
	char	*key;
	char	*value;

	eq_pos = ft_len_till_equal(arg);
	key = ft_substr(arg, 0, eq_pos);
	value = ft_substr(arg, eq_pos + 1, ft_strlen(arg) - eq_pos - 1);
	if (!key || !value)
		return (free(key), free(value));
	add_var_to_env(env, key, value, 1);
	free(key);
	free(value);
}

static int	process_all_args(t_commands *cmd, t_env **env)
{
	int	i;
	int	err;

	i = 1;
	err = 0;
	while (cmd->arg[i])
	{
		if (!parse_export(cmd->arg[i]))
		{
			print_err(cmd->arg[i]);
			err = 1;
		}
		else
			process_arg(env, cmd->arg[i]);
		i++;
	}
	return (err);
}

int	builtin_export(t_commands *cmd, t_env **env)
{
	t_env	**arr;
	int		count;
	int		i;

	if (cmd->arg[1])
		return (process_all_args(cmd, env));
	count = get_sorted_env(*env, &arr);
	if (count <= 0)
		return (0);
	i = 0;
	while (i < count)
	{
		ft_printf("declare -x %s=\"%s\"\n", arr[i]->key, arr[i]->value);
		i++;
	}
	free(arr);
	return (0);
}

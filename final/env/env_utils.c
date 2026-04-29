/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 15:46:11 by anisabel          #+#    #+#             */
/*   Updated: 2026/04/28 01:24:16 by anisabel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	add_to_env(t_env **env, t_env *new_node)
{
	t_env	*current;

	if (!env || !new_node)
		return ;
	if (!*env)
	{
		*env = new_node;
		return ;
	}
	current = *env;
	while (current->next)
		current = current->next;
	current->next = new_node;
}

t_env	*new_env_node(char *key, char *value, int visible)
{
	t_env	*new_node;

	if (!key)
		return (NULL);
	new_node = calloc(1, sizeof(t_env));
	if (!new_node)
		return (NULL);
	new_node->key = ft_strdup(key);
	if (!new_node->key)
		return (free(new_node), NULL);
	if (value)
	{
		new_node->value = ft_strdup(value);
		if (!new_node->value)
		{
			free(new_node->key);
			free(new_node);
			return (NULL);
		}
	}
	new_node->visible = visible;
	return (new_node);
}

int	ft_len_till_equal(char *str)
{
	int		i;

	i = 0;
	while (str[i] && str[i] != '=')
		i++;
	return (i);
}

char	**create_env_array(t_env *env)
{
	char	**envp;
	int		count;
	int		i;
	t_env	*current;

	count = envp_size(env);
	envp = calloc(count + 1, sizeof(char *));
	if (!envp)
		return (NULL);
	i = 0;
	current = env;
	while (current && i < count)
	{
		envp[i] = join_env(current);
		if (!envp[i])
			return (free_array(envp), NULL);
		i++;
		counter_util(&count, &current);
	}
	envp[i] = NULL;
	return (envp);
}

char	*join_env(t_env *env)
{
	char	*result;
	int		i;
	int		j;

	if (!env)
		return (NULL);
	result = malloc(ft_strlen(env->key) + ft_strlen(env->value) + 2);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (env->key[j])
		result[i++] = env->key[j++];
	result[i++] = '=';
	j = 0;
	while (env->value[j])
		result[i++] = env->value[j++];
	result[i] = '\0';
	return (result);
}

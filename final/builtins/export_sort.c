/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 15:00:00 by anisabel        #+#    #+#             */
/*   Updated: 2026/04/28 15:00:00 by anisabel        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	env_cmp(const void *a, const void *b)
{
	t_env	*ea;
	t_env	*eb;

	ea = *(t_env **)a;
	eb = *(t_env **)b;
	return (ft_strcmp(ea->key, eb->key));
}

static int	count_visible_env(t_env *env)
{
	int		count;
	t_env	*tmp;

	count = 0;
	tmp = env;
	while (tmp)
	{
		if (tmp->visible)
			count++;
		tmp = tmp->next;
	}
	return (count);
}

static void	fill_env_array(t_env *env, t_env **arr, int *idx)
{
	while (env)
	{
		if (env->visible)
			arr[(*idx)++] = env;
		env = env->next;
	}
}

int	get_sorted_env(t_env *env, t_env ***arr)
{
	int	count;
	int	idx;

	count = count_visible_env(env);
	if (count == 0)
		return (0);
	*arr = malloc(count * sizeof(t_env *));
	if (!*arr)
		return (0);
	idx = 0;
	fill_env_array(env, *arr, &idx);
	qsort(*arr, count, sizeof(t_env *), env_cmp);
	return (count);
}

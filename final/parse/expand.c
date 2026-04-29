/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/27 15:38:33 by joabotel          #+#    #+#             */
/*   Updated: 2026/04/29 20:29:42 by anisabel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*get_env_value(t_env *env, char *key)
{
	int		key_len;
	t_env	*tmp;
	char	cwd[PATH_SIZE];

	if (!key)
		return (NULL);
	if (ft_strcmp(key, "PWD") == 0)
	{
		if (getcwd(cwd, PATH_SIZE))
			return (ft_strdup(cwd));
		return (NULL);
	}
	key_len = ft_strlen(key);
	tmp = env;
	while (tmp)
	{
		if (!tmp->key || !tmp->value || ft_strlen(tmp->key) != (size_t)key_len)
			tmp = tmp->next;
		else if (ft_strncmp(tmp->key, key, key_len) == 0)
			return (ft_strdup(tmp->value));
		else
			tmp = tmp->next;
	}
	return (NULL);
}

static void	extract_var_name(char *str, int *i, char **name, int *name_len)
{
	*name_len = 0;
	*name = NULL;
	if (str[*i] == '?')
	{
		(*i)++;
		*name = ft_strdup("?");
		*name_len = 1;
		return ;
	}
	if (!ft_isalpha(str[*i]) && str[*i] != '_')
	{
		(*i)++;
		return ;
	}
	while (str[*i] && (ft_isalnum(str[*i]) || str[*i] == '_'))
	{
		(*i)++;
		(*name_len)++;
	}
	if (*name_len > 0)
		*name = ft_substr(str, *i - *name_len, *name_len);
}

static char	*process_dollar(char *str, int *i, t_env *env)
{
	t_dollar_ctx	ctx;
	int				name_len;

	(void)env;
	ctx.result = NULL;
	(*i)++;
	extract_var_name(str, i, &ctx.var_name, &name_len);
	if (!ctx.var_name)
		return (ctx.result = malloc(2),
			ctx.result && (ctx.result[0] = '$', ctx.result[1] = '\0'),
			ctx.result);
	if (ctx.var_name[0] == '?' && ctx.var_name[1] == '\0')
	{
		free(ctx.var_name);
		return (ctx.var_name = ft_itoa(g_last_status), ctx.var_name);
	}
	ctx.result = get_env_value(env, ctx.var_name);
	if (!ctx.result)
		ctx.result = ft_strdup("");
	free(ctx.var_name);
	return (ctx.result);
}

void	expand_variables_util(char *str, t_env *env, t_expand_ctx *ctx)
{
	while (str[ctx->i])
	{
		if ((str[ctx->i] == DQ && !ctx->status.in_sq)
			|| (str[ctx->i] == SQ && !ctx->status.in_dq))
			update_quotes(str[ctx->i++], &ctx->status);
		else if (str[ctx->i] == '$' && !ctx->status.in_sq && str[ctx->i + 1])
		{
			update_quotes(str[ctx->i], &ctx->status);
			ctx->expanded = process_dollar(str, &ctx->i, env);
			if (ctx->expanded)
			{
				ft_strlcpy(ctx->result + ctx->j, ctx->expanded,
					ft_strlen(ctx->expanded) + 1);
				ctx->j += ft_strlen(ctx->expanded);
				free(ctx->expanded);
			}
		}
		else
		{
			update_quotes(str[ctx->i], &ctx->status);
			ctx->result[ctx->j++] = str[ctx->i++];
		}
	}
	ctx->result[ctx->j] = '\0';
}

char	*expand_variables(char *str, t_env *env)
{
	t_expand_ctx	ctx;

	if (!str)
		return (NULL);
	if (!env)
		return (ft_strdup(str));
	ctx.i = 0;
	ctx.j = 0;
	ctx.result = malloc(ft_strlen(str) * 4 + 1);
	if (!ctx.result)
		return (ft_strdup(str));
	ctx.status.in_sq = false;
	ctx.status.in_dq = false;
	expand_variables_util(str, env, &ctx);
	return (ctx.result);
}

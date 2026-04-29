/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joabotel <joabotel@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 02:13:27 by anisabel          #+#    #+#             */
/*   Updated: 2026/04/27 15:39:04 by joabotel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free (array[i]);
		i++;
	}
	free(array);
}

void	clear_env(t_env *env)
{
	t_env	*temp;

	if (!env)
		return ;
	while (env)
	{
		temp = env->next;
		free(env->key);
		free(env->value);
		free (env);
		env = temp;
	}
}

void	free_tokens(t_token **token)
{
	t_token	*current;

	while (*token)
	{
		current = (*token)->next;
		free((*token)->content);
		free(*token);
		*token = current;
	}
}

void	free_redir(t_redir *redir)
{
	t_redir	*current;

	while (redir)
	{
		current = redir->next;
		free(redir->content);
		free(redir);
		redir = current;
	}
}

void	free_commands(t_commands *cmd)
{
	t_commands	*current;

	while (cmd)
	{
		current = cmd->next;
		free_array(cmd->arg);
		free_tokens(&cmd->token);
		free_redir(cmd->redir);
		free(cmd);
		cmd = current;
	}
}

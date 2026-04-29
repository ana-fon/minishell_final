/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils_6.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anisabel <anisabel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 20:40:44 by anisabel          #+#    #+#             */
/*   Updated: 2026/04/29 20:43:00 by anisabel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_commands	*create_command(char *cmd, t_env *env)
{
	t_commands	*command;

	command = calloc(1, sizeof(t_commands));
	if (!command)
		return (NULL);
	command->env = env;
	command->token = tokenize_command(cmd);
	if (!command->token)
		return (free(command), NULL);
	expand_tokens(command->token, env);
	if (!validate_tokens(command->token))
		return (free_commands(command), NULL);
	if (!build_redir(command))
		return (free_commands(command), NULL);
	if (!build_argv(command))
		command->next = NULL;
	return (command);
}

void	expand_tokens(t_token *token, t_env *env)
{
	while (token)
	{
		expand_tokens_utils(token, env);
		token = token->next;
	}
}

void	expand_tokens_utils(t_token *token, t_env *env)
{
	char	cwd[PATH_SIZE];
	char	*expanded;

	if (token->type == WORD && token->content)
	{
		if (ft_strcmp(token->content, "$PWD") == 0
			&& getcwd(cwd, PATH_SIZE))
		{
			free(token->content);
			token->content = ft_strdup(cwd);
		}
		else
		{
			expanded = expand_variables(token->content, env);
			if (expanded)
			{
				free(token->content);
				token->content = expanded;
			}
		}
	}
}


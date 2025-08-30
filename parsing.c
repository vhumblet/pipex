/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhumblet <vhumblet@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 19:13:59 by vhumblet          #+#    #+#             */
/*   Updated: 2025/08/14 18:35:19 by vhumblet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*get_path(char **envp)
{
	int	i;

	i = -1;
	while (envp[++i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (envp[i] + 5);
	}
	return (NULL);
}

char	*envp_to_path(char **envp, char *cmd)
{
	char	*path;
	char	**bins;
	char	*joins[3];
	int		i;	

	path = get_path(envp);
	bins = ft_split(path, ':');
	if (!bins)
		return (NULL);
	i = -1;
	while (bins[++i])
	{
		joins[0] = bins[i];
		joins[1] = "/";
		joins[2] = cmd;
		path = ft_strjoin_arr(3, joins, "");
		if (!path)
			return (ft_free_arr(bins), free(bins), NULL);
		if (access(path, F_OK) == 0)
			return (ft_free_arr(bins), free(bins), path);
		free(path);
	}
	ft_free_arr(bins);
	free(bins);
	return (NULL);
}

static void	ft_cmds_split_strs(t_cmds *cmds, int ac, char **av)
{
	int	i;

	i = -1;
	while (++i < ac - 3)
	{
		cmds->cmd_list[i] = ft_split(av[i + 2], ' ');
		if (cmds->cmd_list[i] && !cmds->cmd_list[i][0])
		{
			free(cmds->cmd_list[i]);
			cmds->cmd_list[i] = ft_calloc(2, sizeof(char *));
			if (!cmds->cmd_list[i])
				ft_free_and_exit(cmds, 1);
			cmds->cmd_list[i][0] = ft_strdup("");
			if (!cmds->cmd_list[i])
				ft_free_and_exit(cmds, 1);
		}
		cmds->proc_count = i;
	}
}

void	ft_pars_cmds(t_cmds *cmds, int ac, char **av)
{
	char	***cmds_av;

	cmds_av = (char ***)ft_calloc((ac - 2), sizeof(char **));
	if (!cmds_av)
		exit(EXIT_FAILURE);
	cmds->input = av[1];
	cmds->output = av[ac - 1];
	cmds->cmd_list = cmds_av;
	ft_cmds_split_strs(cmds, ac, av);
}

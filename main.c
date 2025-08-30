/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhumblet <vhumblet@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 14:21:39 by vhumblet          #+#    #+#             */
/*   Updated: 2025/08/14 17:53:36 by vhumblet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_free_arr(char **arr)
{
	int	i;

	i = -1;
	while (arr[++i])
		free(arr[i]);
}

void	ft_putstr_and_error(char *str, char *err, int fd)
{
	if (!str || !err)
		return ;
	write(fd, str, ft_strlen(str));
	write(fd, ": ", 2);
	write(fd, err, ft_strlen(err));
	write(fd, "\n", 1);
}

void	ft_free_and_exit(t_cmds *cmds, int code)
{
	int	i;
	int	j;

	i = -1;
	if (code > 0)
		perror("An error ocurred while executing the program");
	if (cmds->cmd_list)
	{
		while (cmds->cmd_list[++i])
		{
			j = -1;
			while (cmds->cmd_list[i][++j])
				free(cmds->cmd_list[i][j]);
			free(cmds->cmd_list[i]);
		}
		free(cmds->cmd_list);
	}
	exit(code);
}

int	main(int ac, char **av, char **envp)
{
	t_cmds	cmds;

	ft_bzero(&cmds, sizeof(t_cmds));
	if (ac != 5)
		return (write(1, "Pipex need 4 agruments\n", 24), 1);
	ft_pars_cmds(&cmds, ac, av);
	cmds.envp = envp;
	pipex(&cmds);
	ft_free_and_exit(&cmds, 0);
}

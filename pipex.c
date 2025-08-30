/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhumblet <vhumblet@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 14:21:28 by vhumblet          #+#    #+#             */
/*   Updated: 2025/08/14 18:33:57 by vhumblet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	cmd_exec(int fdin, int fdout, char **cmd, char **envp)
{
	char	*path;

	if (dup2(fdin, STDIN_FILENO) < 0)
		return (perror("dup2 failed :"), 3);
	close(fdin);
	if (dup2(fdout, STDOUT_FILENO) < 0)
		return (perror("dup2 failed :"), 3);
	close(fdout);
	if (cmd[0] == NULL)
		return (5);
	if (cmd[0][0] == '/')
		if (access(cmd[0], F_OK) == 0)
			if (execve(cmd[0], cmd, envp) == -1)
				return (perror("Could not execute execve"), 1);
	path = envp_to_path(envp, cmd[0]);
	if (!path || ft_strncmp(cmd[0], "", 1) == 0)
	{
		if (path)
			free(path);
		return (2);
	}
	if (execve(path, cmd, envp) == -1)
		return (perror("Could not execute execve"), 1);
	return (0);
}

static void	first_child(t_cmds *cmds)
{
	int	fdin;
	int	fdout;
	int	result;

	fdin = open(cmds->input, O_RDONLY);
	if (fdin == -1)
		ft_free_and_exit(cmds, 1);
	close(cmds->pipe[0]);
	fdout = cmds->pipe[1];
	result = cmd_exec(fdin, fdout, cmds->cmd_list[0], cmds->envp);
	if (result == 5)
		write(2, "permission denied\n", 19);
	else if (result == 2)
		ft_putstr_and_error(cmds->cmd_list[0][0], "Command not found", 2);
}

static void	second_child(t_cmds *cmds)
{
	int	fdin;
	int	fdout;
	int	result;

	fdin = cmds->pipe[0];
	fdout = open(cmds->output, O_WRONLY | O_TRUNC | O_CREAT, 0644);
	if (fdout == -1)
		ft_free_and_exit(cmds, 1);
	close(cmds->pipe[1]);
	result = cmd_exec(fdin, fdout, cmds->cmd_list[1], cmds->envp);
	if (result == 5)
		write(2, "permission denied", 18);
	else if (result == 2)
		ft_putstr_and_error(cmds->cmd_list[1][0], "Command not found", 2);
}

void	pipex(t_cmds *cmds)
{
	if (pipe(cmds->pipe) == -1)
		ft_free_and_exit(cmds, 2);
	cmds->pid1 = fork();
	if (cmds->pid1 == -1)
		ft_free_and_exit(cmds, 1);
	if (cmds->pid1 == 0)
		first_child(cmds);
	cmds->pid2 = fork();
	if (cmds->pid2 == -1)
		ft_free_and_exit(cmds, 1);
	if (cmds->pid2 == 0)
		second_child(cmds);
	close(cmds->pipe[0]);
	close(cmds->pipe[1]);
	waitpid(cmds->pid1, NULL, 0);
	waitpid(cmds->pid2, NULL, 0);
}

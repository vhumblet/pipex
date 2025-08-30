/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhumblet <vhumblet@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 14:21:22 by vhumblet          #+#    #+#             */
/*   Updated: 2025/08/14 17:53:55 by vhumblet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdio.h>
# include <errno.h>
# include <unistd.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <sys/errno.h>
# include <signal.h>
# include <fcntl.h>

typedef struct s_cmds
{
	char	***cmd_list;
	pid_t	pid1;
	pid_t	pid2;
	int		pipe[2];
	char	*input;
	char	*output;
	int		proc_count;
	char	**envp;
}		t_cmds;

//pipex
void	pipex(t_cmds *cmds);
void	ft_free_and_exit(t_cmds *cmds, int code);
char	*envp_to_path(char **envp, char *cmd);
void	ft_pars_cmds(t_cmds *cmds, int ac, char **av);
void	ft_putstr_and_error(char *str, char *err, int fd);
// libft
char	*ft_strjoin_arr(int size, char **strs, char *sep);
int		ft_strlen(char *str);
char	*ft_strdup(const char *s);
char	**ft_split(char const *s, char c);
void	ft_bzero(void *s, size_t n);
void	*ft_calloc(size_t count, size_t size);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*ft_strjoin(char const *s1, char const *s2);
void	ft_free_arr(char **arr);

#endif

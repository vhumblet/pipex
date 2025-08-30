/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strjoin_arr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhumblet <vhumblet@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 15:58:17 by vhumblet          #+#    #+#             */
/*   Updated: 2025/08/12 22:58:18 by vhumblet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*ft_strcpy(char *dest, char *src)
{
	int	i;

	i = -1;
	while (src[++i])
		dest[i] = src[i];
	dest[i] = '\0';
	return (dest);
}

static int	ft_total_len(char **strs, int size, int sep_len)
{
	int	t_len;
	int	i;

	t_len = 0;
	i = -1;
	while (++i < size)
		t_len += ft_strlen(strs[i]) + sep_len;
	t_len -= sep_len;
	return (t_len);
}

char	*ft_strjoin_arr(int size, char **strs, char *sep)
{
	int		i;
	int		j;
	int		t_len;
	char	*str;

	t_len = ft_total_len(strs, size, ft_strlen(sep));
	str = (char *)malloc(sizeof(char) * (t_len + 1));
	if (!str)
		return (NULL);
	i = -1;
	j = 0;
	while (++i < size)
	{
		ft_strcpy(&str[j], strs[i]);
		j += ft_strlen(strs[i]);
		if (i < size - 1)
		{
			ft_strcpy(&str[j], sep);
			j += ft_strlen(sep);
		}
	}
	str[j] = '\0';
	return (str);
}

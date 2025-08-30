/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vhumblet <vhumblet@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 19:25:48 by vhumblet          #+#    #+#             */
/*   Updated: 2025/08/12 22:55:06 by vhumblet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*tmp;

	i = 0;
	tmp = (unsigned char *)s;
	while (i < n)
	{
		tmp[i] = 0;
		i++;
	}
}

void	*ft_calloc(size_t count, size_t size)
{
	void	*al_mem;
	size_t	tmp;

	if (count != 0 && size != 0)
	{
		tmp = count * size;
		if ((tmp / count) != size)
			return (NULL);
	}
	al_mem = malloc(count * size);
	if (!al_mem)
		return (NULL);
	ft_bzero(al_mem, count * size);
	return (al_mem);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i] && i < n)
		i++;
	if (n == i)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

char	*ft_strdup(const char *s)
{
	char	*str;
	char	*dup;
	int		i;

	str = (char *)s;
	dup = (char *)malloc(sizeof(char) * (ft_strlen(str) + 1));
	if (dup == 0)
		return (0);
	if (!str)
	{
		*dup = '\0';
		return (dup);
	}
	i = 0;
	while (*str)
	{
		dup[i] = *str;
		str++;
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

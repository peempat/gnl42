/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line.c                                   :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: pnanna <pnanna@student.42bangkok.com>     #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/17 22:49:12 by pnanna           #+#    #+#              */
/*   Updated: 2026/12/17 22:51:31 by pnanna          ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*joinword(char *buf, char *tmp, int chck)
{
	char	*join;

	join = NULL;
	if ((chck == 1 || chck == 0) && (buf != NULL))
		join = ft_strjoin(buf, tmp);
	else if ((chck == 1 || chck == 0) && tmp[0] != '\0')
		join = ft_strdup(tmp);
	free(buf);
	free(tmp);
	return (join);
}

static int	read_tmp(int fd, char *tmp, size_t target, size_t size)
{
	size_t	u;
	ssize_t	c;

	u = 0;
	tmp[0] = '\0';
	while (u < target)
	{
		c = read(fd, tmp + u, size);
		if (c <= 0)
			return ((int) c);
		tmp[u + c] = '\0';
		if (ft_strchr(tmp + u, '\n'))
			return (0);
		u = u + c;
	}
	return (1);
}

static char	*read_buf(int fd, char *buf, size_t size)
{
	int		chck;
	size_t	target;
	char	*tmp;

	target = size;
	while (1)
	{
		tmp = malloc(target + size);
		if (!tmp)
		{
			free(buf);
			return (NULL);
		}
		chck = read_tmp(fd, tmp, target, size);
		buf = joinword(buf, tmp, chck);
		if (buf == NULL || chck <= 0)
			return (buf);
		target = ft_strlen(buf);
	}
}

static char	*split_line(char **buf)
{
	char	*l;
	char	*newl;

	l = *buf;
	*buf = NULL;
	newl = ft_strchr(l, '\n');
	if (newl != NULL && newl[1] != '\0')
	{
		*buf = ft_strdup(newl + 1);
		if (!*buf)
		{
			free(l);
			return (NULL);
		}
	}
	if (newl != NULL)
		newl[1] = '\0';
	return (l);
}

char	*get_next_line(int fd)
{
	static char	*buf;
	char		*newl;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, 0, 0) < 0)
	{
		free(buf);
		buf = NULL;
		return (NULL);
	}
	newl = NULL;
	if (buf != NULL)
		newl = ft_strchr(buf, '\n');
	if (newl == NULL)
		buf = read_buf(fd, buf, BUFFER_SIZE);
	if (buf == NULL)
		return (NULL);
	return (split_line(&buf));
}

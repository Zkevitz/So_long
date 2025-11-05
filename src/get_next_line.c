/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/01 11:08:11 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/10 14:33:50 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../get_next_line.h"

void	*ft_free(char **p1, char **p2)
{
	if (p1 && *p1 != NULL)
	{
		free(*p1);
		*p1 = NULL;
	}
	if (p2 && *p2 != NULL)
	{
		free(*p2);
		*p2 = NULL;
	}
	return (NULL);
}

char	*get_join(char *s1, char *s2)
{
	char	*result;
	size_t	len_s1;
	size_t	len_s2;

	if (!s1)
		len_s1 = 0;
	else
		len_s1 = ft_strlen(s1);
	len_s2 = ft_strlen(s2);
	result = malloc(sizeof(char) * (len_s1 + len_s2 + 1));
	if (!result)
		return (ft_free(&s1, &s2));
	ft_memcpy(result, s1, len_s1);
	ft_memcpy(result + len_s1, s2, len_s2);
	result[len_s1 + len_s2] = '\0';
	ft_free(&s1, NULL);
	return (result);
}

char	*get__line(char **buffer)
{
	char	*line;
	char	*tmp;
	size_t	i;

	i = 0;
	if (!*buffer || !**buffer)
		return (ft_free(buffer, NULL));
	while ((*buffer)[i] != '\0' && (*buffer)[i] != '\n')
		i++;
	if ((*buffer)[i] != '\0')
		i++;
	tmp = *buffer;
	line = ft_substr(*buffer, 0, i);
	if (!line)
		return (ft_free(buffer, NULL));
	*buffer = ft_substr(*buffer, i, ft_strlen(*buffer + i));
	if (!buffer)
		return (ft_free(&tmp, &line));
	ft_free(&tmp, NULL);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*buff_read;
	int			byte_read;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	byte_read = 1;
	buff_read = malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buff_read)
		return (ft_free(&buffer, NULL));
	while (!ft_strchr(buffer, '\n') && byte_read > 0)
	{
		byte_read = read(fd, buff_read, BUFFER_SIZE);
		if (byte_read == -1)
			return (ft_free(&buffer, &buff_read));
		if (byte_read > 0)
		{
			buff_read[byte_read] = '\0';
			buffer = get_join(buffer, buff_read);
			if (!buffer)
				return (NULL);
		}
	}
	free(buff_read);
	return (get__line(&buffer));
}

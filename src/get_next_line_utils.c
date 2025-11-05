/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgigot <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 14:34:07 by mgigot            #+#    #+#             */
/*   Updated: 2023/08/10 14:34:09 by mgigot           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i] != '\0')
		i++;
	return (i);
}

char	*ft_substr(const char *str, unsigned int start, size_t len)
{
	char	*result;
	size_t	len_str;

	if (!str)
		return (NULL);
	len_str = ft_strlen(str);
	if (start > len_str)
		len = 0;
	if (len > len_str)
		len = len_str - start;
	result = malloc(sizeof(char) * len + 1);
	if (!result)
		return (NULL);
	ft_memcpy(result, str + start, len);
	result[len] = '\0';
	return (result);
}

void	*ft_memcpy(void *dst, const void *src, size_t len)
{
	unsigned char	*d;
	unsigned char	*s;
	size_t			i;

	i = 0;
	d = (unsigned char *)dst;
	s = (unsigned char *)src;
	if (!d && !s)
		return (NULL);
	while (len > 0)
	{
		d[i] = s[i];
		i++;
		len--;
	}
	return (dst);
}

char	*ft_strchr(const char *str, int c)
{
	char	*ptr;
	char	cc;
	size_t	i;

	i = 0;
	if (!str)
		return (NULL);
	ptr = (char *)str;
	cc = (char)c;
	while (ptr[i] != '\0')
	{
		if (ptr[i] == cc)
			return (&ptr[i]);
		i++;
	}
	if (cc == '\0')
		return (&ptr[i]);
	return (NULL);
}

void	ft_putstr_fd(char *s, int fd)
{
	size_t	len;

	if (!s)
		return ((void) NULL);
	len = ft_strlen(s);
	write(fd, s, len);
}

/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   get_next_line.c									:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/11/04 05:55:50 by judescha		  #+#	#+#			 */
/*   Updated: 2025/01/21 20:07:27 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

char	*buffer_update(char *buffer)
{
	int		j;
	char	*line;

	j = 0;
	while (buffer[j] && buffer[j] != '\n')
		j++;
	if (!buffer[j])
	{
		free(buffer);
		return (NULL);
	}
	line = ft_substr(buffer, j + 1, ft_strlen(buffer) - j);
	free(buffer);
	return (line);
}

char	*ft_line(char *buffer)
{
	int		i;
	char	*line;

	i = 0;
	if (!buffer[i] || !buffer[0])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_substr(buffer, 0, i + 1);
	return (line);
}

char	*ft_append(char *buffer, char *tmp_buf)
{
	char	*tmp;

	tmp = ft_strjoin(buffer, tmp_buf);
	free(buffer);
	return (tmp);
}

char	*buffer_init(int fd, char *buf)
{
	int		bytes_read;
	char	*tmp_buf;

	tmp_buf = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, tmp_buf, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(buf);
			free(tmp_buf);
			return (NULL);
		}
		tmp_buf[bytes_read] = '\0';
		buf = ft_append(buf, tmp_buf);
		if (ft_strchr(buf, '\n'))
			break ;
	}
	free(tmp_buf);
	return (buf);
}

char	*get_next_line(int fd)
{
	char	*buffer;
	char	*line;

	buffer = ft_calloc(1, 1);
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = buffer_init(fd, buffer);
	if (!buffer)
		return (NULL);
	line = ft_line(buffer);
	buffer = buffer_update(buffer);
	free(buffer);
	return (line);
}

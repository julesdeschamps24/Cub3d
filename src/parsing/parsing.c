/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 00:58:09 by sacgarci          #+#    #+#             */
/*   Updated: 2025/07/04 01:00:11 by sacha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error_msg.h"
#include "free.h"
#include "parsing.h"
#include "texture.h"
#include "defined_values.h"
#include <stdlib.h>
#include <unistd.h>

static char	*read_map(int fd)
{
	char	*file;
	char	*tmp;
	int		br;
	char	buf[BUFSIZE];

	br = read(fd, buf, sizeof(buf) - 1);
	buf[br] = '\0';
	if (br == 0)
	{
		ft_printf_err("%s", ERR_EMPTY_MAP);
		return (NULL);
	}
	file = ft_strdup(buf);
	while (file && br > 0)
	{
		br = read(fd, buf, sizeof(buf) - 1);
		buf[br] = '\0';
		tmp = ft_strdup(file);
		free(file);
		file = ft_strjoin(tmp, buf);
		if (tmp)
			free(tmp);
	}
	return (file);
}

int	parsing(char *filename, t_args *args)
{
	int		fd;
	char	*file;
	char	*extension;
	char	*save;

	extension = ft_strnstr(filename, ".cub", ft_strlen(filename));
	if (!extension || *(extension + 4))
		return (error_return(ERR_FORMAT, 1));
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (perror_return(filename, 1));
	file = read_map(fd);
	save = file;
	if (!file || texture_parsing(&file, args) == 1
		|| parse_map(args, file) == 1)
	{
		close(fd);
		if (save != NULL)
			free(save);
		free_args(args);
		return (1);
	}
	close(fd);
	free(save);
	return (0);
}

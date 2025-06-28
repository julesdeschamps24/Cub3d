/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 00:58:09 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/27 00:58:09 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"
#include "texture.h"
#include "error_msg.h"
#include <unistd.h>

int parsing(char *file, t_args *args)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (perror_return(file, 1));
	if(texture_parsing(file, fd, args) == 1)
	{
		close(fd);
		return (1);
	}
	return (0);
}

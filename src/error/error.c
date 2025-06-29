/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sacgarci <marvin@d42.fr>                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 01:02:27 by sacgarci          #+#    #+#             */
/*   Updated: 2025/06/27 01:02:27 by sacgarci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error_msg.h"
#include "struct.h"
#include "free.h"
#include "libft.h"
#include <stdlib.h>

int	freerror_return(void *ptr, int floor, char *err_msg, int status)
{
	if (err_msg != NULL)
		write(2, err_msg, ft_strlen(err_msg));
	if (floor == 1)
		(free((char *)ptr));
	if (floor == 2)
		 free_args((t_args *)ptr);
	return (status);
}

int	perror_return(char *file, int status)
{
	perror(file);
	return (status);
}

int	error_return(char *err_msg, int status)
{
	write(2, err_msg, ft_strlen(err_msg));
	return (status);
}

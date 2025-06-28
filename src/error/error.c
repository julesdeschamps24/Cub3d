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
#include "libft.h"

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

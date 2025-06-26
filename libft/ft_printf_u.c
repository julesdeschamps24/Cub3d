/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_printf_u.c									  :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/28 01:55:31 by judescha		  #+#	#+#			 */
/*   Updated: 2025/03/25 18:40:43 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "ft_printf.h"

static void	ft_putchar(int u, int fd)
{
	char	i;

	i = u + 48;
	write(fd, &i, 1);
}

static int	size_need(unsigned int u)
{
	int	i;

	i = 0;
	if (u == 0)
		return (1);
	while (u != 0)
	{
		if (u <= 9)
			u = 0;
		else
			u /= 10;
		i++;
	}
	return (i);
}

int	ft_printf_u(unsigned int u, int fd)
{
	int	i;

	i = size_need(u);
	if (u <= 9)
		ft_putchar(u, fd);
	else
	{
		ft_printf_u((u / 10), fd);
		ft_printf_u((u % 10), fd);
	}
	return (i);
}

/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_printf_upper_x.c								:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/28 06:01:45 by judescha		  #+#	#+#			 */
/*   Updated: 2025/03/26 09:51:55 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "ft_printf.h"

static int	count_length_of_hex(unsigned int nbr)
{
	int	count;

	count = 0;
	if (nbr == 0)
		return (1);
	while (nbr > 0)
	{
		nbr /= 16;
		count++;
	}
	return (count);
}

static void	ft_putnbr_hex(unsigned int nbr, int fd)
{
	const char	*base = "0123456789ABCDEF";

	if (nbr >= 16)
		ft_putnbr_hex((nbr / 16), fd);
	write(fd, &base[nbr % 16], 1);
}

int	ft_printf_upper_x(unsigned int X, int fd)
{
	ft_putnbr_hex(X, fd);
	return (count_length_of_hex(X));
}

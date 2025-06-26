/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   sprintf_p.c										:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/27 02:00:53 by judescha		  #+#	#+#			 */
/*   Updated: 2025/02/03 08:15:50 by poney53		  ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "ft_sprintf.h"

static int	count_length_of_p(unsigned long long nbr)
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

static void	ft_putnbr_hex(char *str, unsigned long long nbr, int i)
{
	const char	*base = "0123456789abcdef";

	if (nbr >= 16)
	{
		i--;
		ft_putnbr_hex(str, nbr / 16, i);
	}
	str[i] = base[nbr % 16];
}

int	sprintf_p(char *str, void *p, int i)
{
	unsigned long long	address;

	address = (unsigned long long)p;
	if (address == 0)
	{
		r_nil(str, i);
		return (5);
	}
	else
	{
		str[i] = '0';
		str[i + 1] = 'x';
		i += count_length_of_p(address) + 1;
	}
	ft_putnbr_hex(str, address, i);
	str[i + count_length_of_p(address) + 1] = '\0';
	return (count_length_of_p(address));
}

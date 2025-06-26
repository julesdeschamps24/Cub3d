/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   sprintf_x.c										:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/28 02:17:57 by judescha		  #+#	#+#			 */
/*   Updated: 2025/02/04 21:13:31 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "ft_sprintf.h"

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

static void	ft_putnbr_hex(char *str, unsigned int nbr, int i, bool upper)
{
	const char	*base;

	if (upper == false)
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	while (nbr >= 16)
	{
		str[i] = base[nbr % 16];
		nbr /= 16;
		i++;
	}
	str[i] = base[nbr % 16];
}

static void	exchange_num(char *str, int i, int j)
{
	char	tmp;
	int		end;
	int		start;

	start = j - i;
	end = j;
	while (start < end)
	{
		while (start < end - 1)
		{
			tmp = str[start + 1];
			str[start + 1] = str[start];
			str[start] = tmp;
			start++;
		}
		end--;
		start = j - i;
	}
}

int	sprintf_x(char *str, unsigned int x, int i)
{
	bool	upper;
	int		j;

	upper = false;
	j = count_length_of_hex(x);
	ft_putnbr_hex(str, x, i, upper);
	i += j;
	str[i + 1] = '\0';
	exchange_num(str, j, i);
	return (j);
}

int	sprintf_upper_x(char *str, unsigned int X, int i)
{
	bool	upper;
	int		j;

	upper = true;
	j = count_length_of_hex(X);
	ft_putnbr_hex(str, X, i, upper);
	i += j;
	str[i + 1] = '\0';
	exchange_num(str, j, i);
	return (j);
}

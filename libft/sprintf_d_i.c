/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   sprintf_d_i.c									  :+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/28 01:46:13 by judescha		  #+#	#+#			 */
/*   Updated: 2025/02/04 21:13:11 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "ft_sprintf.h"

static int	size_need(int n)
{
	int	i;

	i = 0;
	if (n == -2147483648)
		i = 11;
	while (n != -2147483648)
	{
		if (n < 0)
			n *= -1;
		else if (n <= 9)
			n = -2147483648;
		else
			n /= 10;
		i++;
	}
	return (i);
}

static void	write_char(char *str, int i, char c)
{
	char	tmp;

	tmp = str[i];
	str[i] = c;
	i++;
	str[i] = tmp;
}

static void	conversion(char *str, int d, int i)
{
	const char	*base = "0123456789";

	write_char(str, i, base[d % 10]);
	str[i] = base[d % 10];
	if (d > 10)
	{
		i++;
		conversion(str, d / 10, i);
	}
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

int	sprintf_d_i(char *str, int d, int j)
{
	int	i;

	i = size_need(d);
	if (d == -2147483648)
	{
		int_min(str, j);
		return (i);
	}
	if (d < 0)
	{
		d *= -1;
		str[j] = '-';
		j++;
		i--;
	}
	conversion(str, d, j);
	str[j + i] = '\0';
	exchange_num(str, i, (i + j));
	return (i);
}

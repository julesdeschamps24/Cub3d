/* ************************************************************************** */
/*																			*/
/*														:::	  ::::::::   */
/*   ft_printf.c										:+:	  :+:	:+:   */
/*													+:+ +:+		 +:+	 */
/*   By: judescha <marvin@42.fr>					+#+  +:+	   +#+		*/
/*												+#+#+#+#+#+   +#+		   */
/*   Created: 2024/10/26 04:14:15 by judescha		  #+#	#+#			 */
/*   Updated: 2025/03/25 18:42:33 by judescha		 ###   ########.fr	   */
/*																			*/
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft.h"

static int	else_percent(int i, char input, int fd)
{
	i += write(fd, "%", 1);
	i += write(fd, &(input), 1);
	return (i);
}

static int	input_type(const char *input, va_list args, int fd)
{
	int	i;

	i = 0;
	if (*input == 'c')
		i += ft_printf_c(va_arg(args, int), fd);
	else if (*input == 's')
		i += ft_printf_s(va_arg(args, char *), fd);
	else if (*input == 'p')
		i += ft_printf_p(va_arg(args, void *), fd);
	else if (*input == 'd' || *input == 'i')
		i += ft_printf_d_i(va_arg(args, int), fd);
	else if (*input == 'u')
		i += ft_printf_u(va_arg(args, unsigned int), fd);
	else if (*input == 'x')
		i += ft_printf_x(va_arg(args, unsigned int), fd);
	else if (*input == 'X')
		i += ft_printf_upper_x(va_arg(args, unsigned int), fd);
	else
		i += ft_printf_c('%', fd);
	return (i);
}

int	ft_printf(const char *input, ...)
{
	va_list	args;
	size_t	i;

	i = 0;
	if (!input)
		return (-1);
	va_start(args, input);
	while (*input != '\0')
	{
		if (*input == '%')
		{
			input++;
			if (*input == '\0')
				return (-1);
			if (ft_strchr("cspdiuxX%", *input))
				i += input_type(input, args, 1);
			else
				i = else_percent(i, *input, 1);
		}
		else
			i += ft_printf_c(*input, 1);
		input++;
	}
	va_end(args);
	return (i);
}

int	ft_printf_err(const char *input, ...)
{
	va_list	args;
	size_t	i;

	i = 0;
	if (!input)
		return (-1);
	va_start(args, input);
	while (*input != '\0')
	{
		if (*input == '%')
		{
			input++;
			if (*input == '\0')
				return (-1);
			if (ft_strchr("cspdiuxX%", *input))
				i += input_type(input, args, 2);
			else
				i = else_percent(i, *input, 2);
		}
		else
			i += ft_printf_c(*input, 2);
		input++;
	}
	va_end(args);
	return (i);
}

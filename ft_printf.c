/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_printf.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: jialum <jialum@student.42kl.edu.my>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/25 09:20:21 by jialum           #+#    #+#              */
/*   Updated: 2026/12/27 10:45:12 by jialum          ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_convert(char c, va_list *args)
{
	if (!c)
		return (-1);
	if (c == 's')
		return (ft_putstr(va_arg(*args, char *)));
	if (c == 'c')
		return (ft_putchar(va_arg(*args, int)));
	if (c == '%')
		return (ft_putchar('%'));
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*args, int)));
	if (c == 'u')
		return (ft_putunsigned(va_arg(*args, unsigned int)));
	if (c == 'x')
		return (ft_puthex(va_arg(*args, unsigned int), "0123456789abcdef"));
	if (c == 'X')
		return (ft_puthex(va_arg(*args, unsigned int), "0123456789ABCDEF"));
	if (c == 'p')
		return (ft_putptr(va_arg(*args, void *)));
	return (0);
}

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		count;
	int		ret;

	if (!str)
		return (-1);
	count = 0;
	va_start(args, str);
	while (*str)
	{
		if (*str == '%')
			ret = ft_convert(*(++str), &args);
		else
			ret = ft_putchar(*str);
		if (ret < 0)
		{
			va_end(args);
			return (-1);
		}
		count += ret;
		str++;
	}
	va_end(args);
	return (count);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 13:50:55 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/07/04 14:10:17 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_return(va_list args, int value)
{
	va_end(args);
	return (value);
}

static int	ft_handle_format(va_list args, char specifier)
{
	if (specifier == 'c')
		return (ft_putchar_pf(va_arg(args, int)));
	else if (specifier == 's')
		return (ft_putstr_pf(va_arg(args, char *)));
	else if (specifier == 'p')
		return (ft_putptr_pf(va_arg(args, void *)));
	else if (specifier == 'i' || specifier == 'd')
		return (ft_putnbr_pf(va_arg(args, int)));
	else if (specifier == 'u')
		return (ft_putunsigned_pf(va_arg(args, unsigned int)));
	else if (specifier == 'x' || specifier == 'X')
		return (ft_puthex_pf(va_arg(args, unsigned int), specifier));
	else if (specifier == '%')
		return (ft_putchar_pf('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;
	int		i;

	if (!format)
		return (-1);
	va_start(args, format);
	count = 0;
	i = 0;
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			if (ft_check(&count, ft_handle_format(args, format[++i])) == -1)
				return (ft_return(args, -1));
		}
		else if (ft_check(&count, ft_putchar_pf(format[i])) == -1)
			return (ft_return(args, -1));
		i++;
	}
	va_end(args);
	return (count);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthex_pf.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 14:49:54 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/07/04 14:06:58 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex_pf(unsigned int n, char format)
{
	int		count;
	char	*digits;

	count = 0;
	if (format == 'x')
		digits = "0123456789abcdef";
	else
		digits = "0123456789ABCDEF";
	if (n >= 16)
	{
		if (ft_check(&count, ft_puthex_pf(n / 16, format)) == -1)
			return (-1);
	}
	if (ft_check(&count, ft_putchar_pf(digits[n % 16])) == -1)
		return (-1);
	return (count);
}

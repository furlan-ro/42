/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr_pf.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 15:10:51 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/07/03 16:35:16 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_puthex_ptr(unsigned long num)
{
	int		count;
	char	*digits;

	count = 0;
	digits = "0123456789abcdef";
	if (num >= 16)
	{
		if (ft_check(&count, ft_puthex_ptr(num / 16)) == -1)
			return (-1);
	}
	if (ft_check(&count, ft_putchar_pf(digits[num % 16])) == -1)
		return (-1);
	return (count);
}

int	ft_putptr_pf(void *ptr)
{
	int				count;
	unsigned long	adress;

	count = 0;
	if (!ptr)
		return (ft_putstr_pf("(nil)"));
	if (ft_check(&count, ft_putstr_pf("0x")) == -1)
		return (-1);
	adress = (unsigned long)ptr;
	if (ft_check(&count, ft_puthex_ptr(adress)) == -1)
		return (-1);
	return (count);
}

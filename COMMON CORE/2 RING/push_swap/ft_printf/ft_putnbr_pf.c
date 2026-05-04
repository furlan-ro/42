/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_pf.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 11:53:20 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/07/04 14:06:09 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr_pf(int nb)
{
	long	num;
	int		count;

	num = nb;
	count = 0;
	if (num < 0)
	{
		if (ft_check(&count, ft_putchar_pf('-')) == -1)
			return (-1);
		num = -num;
	}
	if (num >= 10)
	{
		if (ft_check(&count, ft_putnbr_pf(num / 10)) == -1)
			return (-1);
	}
	if (ft_check(&count, ft_putchar_pf((num % 10) + '0')) == -1)
		return (-1);
	return (count);
}

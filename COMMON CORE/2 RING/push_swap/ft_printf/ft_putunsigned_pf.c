/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putunsigned_pf.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 14:42:56 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/07/03 16:26:47 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putunsigned_pf(unsigned int n)
{
	int	count;

	count = 0;
	if (n >= 10)
	{
		if (ft_check(&count, ft_putunsigned_pf(n / 10)) == -1)
			return (-1);
	}
	if (ft_check(&count, ft_putchar_pf((n % 10) + '0')) == -1)
		return (-1);
	return (count);
}

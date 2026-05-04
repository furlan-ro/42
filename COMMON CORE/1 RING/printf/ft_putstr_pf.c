/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_pf.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 11:45:02 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/07/30 14:54:02 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr_pf(char *s)
{
	int	count;

	count = 0;
	if (!s)
		s = "(null)";
	if (write(1, "", 0) == -1)
		return (-1);
	while (*s)
	{
		if (ft_check(&count, ft_putchar_pf(*s)) == -1)
			return (-1);
		s++;
	}
	return (count);
}

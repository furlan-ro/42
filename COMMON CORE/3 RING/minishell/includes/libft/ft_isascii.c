/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isascii.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 13:30:31 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/12 14:41:16 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isascii(int i)
{
	return (i >= 0 && i <= 127);
}

#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	main(void)
{
	ft_putchar(ft_isascii(' ') + '0');
	ft_putchar('\n');
	ft_putchar(ft_isascii('0') + '0');
	ft_putchar('\n');
	ft_putchar(ft_isascii('A') + '0');
	ft_putchar('\n');
	return (0);
}

#endif

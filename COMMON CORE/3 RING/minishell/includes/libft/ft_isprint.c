/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 14:14:08 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/12 14:50:25 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isprint(int i)
{
	return ((i >= 32 && i <= 126));
}

#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	main(void)
{
	ft_putchar(ft_isprint('A') + '0');
	ft_putchar('\n');
	ft_putchar(ft_isprint('-') + '0');
	ft_putchar('\n');
	ft_putchar(ft_isprint(' ') + '0');
	ft_putchar('\n');
	return (0);
}

#endif

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalnum.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 13:03:33 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/12 14:45:32 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isalnum(int i)
{
	if (i >= 65 && i <= 90)
		return (1);
	if (i >= 97 && i <= 122)
		return (1);
	if (i >= '0' && i <= '9')
		return (1);
	else
		return (0);
}
#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	main(void)
{
	ft_putchar(ft_isalnum('-') + '0');
	ft_putchar('\n');
	ft_putchar(ft_isalnum('A') + '0');
	ft_putchar('\n');
	ft_putchar(ft_isalnum('5') + '0');
	ft_putchar('\n');
	return (0);
}

#endif

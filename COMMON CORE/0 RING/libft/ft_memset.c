/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 12:50:50 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/12 14:50:57 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *str, int ch, size_t n)
{
	char	*a;

	a = (char *)str;
	while (n > 0)
	{
		a[n - 1] = ch;
		n--;
	}
	return (str);
}

#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putstr(char *str)
{
	while (*str)
	{
		write(1, str, 1);
		str++;
	}
}

void	ft_putnbr(int nb)
{
	if (nb >= 10)
		ft_putnbr(nb / 10);
	ft_putchar((nb % 10) + '0');
}

int	main(void)
{
	char	buffer[11];

	ft_memset(buffer, '1', 10);
	buffer[10] = '\0';
	ft_putstr(buffer);
	ft_putchar('\n');
	return (0);
}
#endif

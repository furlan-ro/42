/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 12:59:23 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/16 13:36:37 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t			i;
	unsigned char	*ptr1;
	unsigned char	*ptr2;

	i = 0;
	ptr1 = (unsigned char *)s1;
	ptr2 = (unsigned char *)s2;
	while (i < n)
	{
		if (ptr1[i] != ptr2[i])
			return (ptr1[i] - ptr2[i]);
		i++;
	}
	return (0);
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
	if (nb < 0)
	{
		ft_putchar('-');
		nb = -nb;
	}
	if (nb >= 10)
		ft_putnbr(nb / 10);
	ft_putchar((nb % 10) + '0');
}

int	main(void)
{
	char	data1[6];
	char	data2[6];
	int		result;

	data1[0] = 'H';
	data1[1] = 'e';
	data1[2] = 'l';
	data1[3] = '\0';
	data1[4] = 'l';
	data1[5] = 'o';
	data2[0] = 'H';
	data2[1] = 'e';
	data2[2] = 'l';
	data2[3] = '\0';
	data2[4] = 'l';
	data2[5] = 'o';
	result = ft_memcmp(data1, data2, 6);
	ft_putstr("Test 1 (same: ");
	ft_putnbr(result);
	ft_putstr("\n");
	result = ft_memcmp(data1, data2, 4);
	ft_putstr("Test 4 (NULL): ");
	ft_putnbr(result);
	ft_putstr("\n");
	return (0);
}

#endif

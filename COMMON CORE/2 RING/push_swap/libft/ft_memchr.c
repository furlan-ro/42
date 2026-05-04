/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 11:34:12 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/26 17:07:01 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	const unsigned char	*ptr;
	size_t				i;

	ptr = (const unsigned char *)s;
	i = 0;
	while (i < n)
	{
		if (ptr[i] == (unsigned char)c)
			return ((void *)(ptr + i));
		i++;
	}
	return (NULL);
}

#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putnbr(int nb)
{
	if (nb < 0)
	{
		ft_putchar('-');
		nb = -nb;
	}
	if (nb >= 10)
	{
		ft_putnbr(nb / 10);
		ft_putchar((nb % 10) + '0');
	}
}

void	ft_putstr(char *str)
{
	while (*str)
	{
		write(1, str, 1);
		str++;
	}
}

int	main(void)
{
	char	data[6];
	void	*result;

	data[0] = 'H';
	data[1] = 'e';
	data[2] = 'l';
	data[3] = '\0';
	data[4] = 'l';
	data[5] = 'o';
	result = ft_memchr(data, 'l', 6);
	ft_putstr("Test 1: ");
	if (result != NULL)
		ft_putstr("Found!\n");
	else
		ft_putstr("Not found\n");
	result = ft_memchr(data, 'o', 6);
	ft_putstr("Test 2: ");
	if (result != NULL)
		ft_putstr("Found!\n");
	else
		ft_putstr("Not found\n");
	return (0);
}

#endif

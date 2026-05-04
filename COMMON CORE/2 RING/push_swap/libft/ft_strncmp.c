/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 14:19:22 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/17 11:10:59 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		if (s1[i] != s2[i] || s1[i] == '\0')
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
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
	int	result;

	result = ft_strncmp("Hello", "Hallo", 5);
	ft_putstr("Test 1: ");
	ft_putnbr(result);
	ft_putchar('\n');
	result = ft_strncmp("Hello", "Hello", 5);
	ft_putstr("Test 2: ");
	ft_putnbr(result);
	ft_putchar('\n');
	result = ft_strncmp("Hallo", "Hello", 5);
	ft_putstr("Test 3: ");
	ft_putnbr(result);
	ft_putchar('\n');
	return (0);
}

#endif

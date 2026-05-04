/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 10:29:35 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/12 14:39:51 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	char	*str;
	size_t	i;

	str = (char *)s;
	i = 0;
	while (i < n)
	{
		str[i] = 0;
		i++;
	}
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

int	main(void)
{
	char	arr;
	int		i;

	arr[1] = 1;
	arr[2] = 2;
	arr[3] = 3;
	arr[4] = 4;
	arr[5] = 5;
	i = 0;
	while (i < 5)
	{
		ft_putchar(arr[i] + '0');
		i++;
	}
	ft_putchar('\n');
	ft_bzero(arr, i);
	i = 0;
	while (i < 5)
	{
		ft_putchar(arr[i] + '0');
		i++;
	}
	ft_putchar('\n');
	return (0);
}

#endif

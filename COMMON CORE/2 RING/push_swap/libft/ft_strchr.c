/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 16:42:33 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/26 17:07:41 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if (c == '\0')
		return ((char *)s);
	return (NULL);
}

#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putstr(char *str)
{
	if (!str)
		return (ft_putstr("No corresponding character"));
	while (*str)
	{
		write(1, str, 1);
		str++;
	}
}

int	main(void)
{
	char	*test1;
	char	*test2;
	char	*test3;
	char	letter;

	letter = 'o';
	test1 = "Hello";
	test2 = "Oh la la";
	test3 = "Goodbye";
	ft_putstr(test1);
	ft_putchar('\n');
	ft_putstr(ft_strchr(test1, letter));
	ft_putchar('\n');
	ft_putstr(test3);
	ft_putchar('\n');
	ft_putstr(ft_strchr(test3, letter));
	ft_putchar('\n');
	ft_putstr(test2);
	ft_putchar('\n');
	ft_putstr(ft_strchr(test2, letter));
	ft_putchar('\n');
	return (0);
}

#endif

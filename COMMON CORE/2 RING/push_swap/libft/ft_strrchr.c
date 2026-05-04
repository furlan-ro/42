/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 09:58:37 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/12 14:48:56 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char	*last;

	last = NULL;
	while (*s)
	{
		if (*s == (char)c)
			last = (char *)s;
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (last);
}

#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putstr(char *str)
{
	if (!str)
		return (ft_putstr("Invalid character"));
	while (*str)
	{
		write(1, str, 1);
		str++;
	}
}

int	main(void)
{
	char	*str1;
	char	*str2;
	char	letter;

	str1 = "Hello World";
	str2 = "Hey Hell";
	letter = 'l';
	ft_putstr(str1);
	ft_putchar('\n');
	ft_putstr(ft_strrchr(str1, letter));
	ft_putchar('\n');
	ft_putstr(str2);
	ft_putchar('\n');
	ft_putstr(ft_strrchr(str2, letter));
	ft_putchar('\n');
	return (0);
}

#endif

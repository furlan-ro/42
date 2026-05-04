/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/11 15:48:30 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/12 14:52:13 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_tolower(int c)
{
	if (c >= 65 && c <= 90)
		return (c + 32);
	else
		return (c);
}

#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	main(void)
{
	char	letter;

	letter = 'A';
	ft_putchar(ft_tolower(letter));
	ft_putchar('\n');
	return (0);
}
#endif

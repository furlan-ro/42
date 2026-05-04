/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 10:46:01 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/06/12 14:46:31 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isdigit(int i)
{
	return (i >= '0' && i <= '9');
}

#ifdef TEST

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

int	main(void)
{
	ft_putchar(ft_isdigit('5') + '0');
	ft_putchar('\n');
	ft_putchar(ft_isdigit('a') + '0');
	ft_putchar('\n');
	ft_putchar(ft_isdigit('-') + '0');
	ft_putchar('\n');
	return (0);
}

#endif

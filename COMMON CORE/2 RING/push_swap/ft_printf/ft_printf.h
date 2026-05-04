/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 10:27:56 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/07/03 16:24:48 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

int	ft_putchar_pf(char c);
int	ft_putstr_pf(char *s);
int	ft_putnbr_pf(int nb);
int	ft_putunsigned_pf(unsigned int n);
int	ft_puthex_pf(unsigned int n, char format);
int	ft_putptr_pf(void *ptr);
int	ft_printf(const char *format, ...);
int	ft_check(int *count, int result);

#endif

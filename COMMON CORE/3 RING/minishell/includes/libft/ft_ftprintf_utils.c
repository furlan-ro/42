/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ftprintf_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 14:51:04 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/11 14:51:44 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdarg.h>
#include <string.h>

size_t	measure_string_arg(va_list *ap)
{
	char	*s;

	s = va_arg(*ap, char *);
	if (s)
		return (strlen(s));
	return (6);
}

size_t	process_format_measure(const char **p, va_list *ap)
{
	size_t	size;

	size = 0;
	(*p)++;
	if (**p == 's')
		size = measure_string_arg(ap);
	else if (**p == '%')
		size = 1;
	else
		size = 2;
	if (**p)
		(*p)++;
	return (size);
}

size_t	measure_format(const char *format, va_list *ap)
{
	const char	*p;
	size_t		needed;

	p = format;
	needed = 0;
	while (*p)
	{
		if (*p == '%')
			needed += process_format_measure(&p, ap);
		else
		{
			needed++;
			p++;
		}
	}
	return (needed);
}

void	copy_string_arg(char *out, size_t *i, va_list *ap)
{
	char	*s;
	size_t	len;

	s = va_arg(*ap, char *);
	if (s)
	{
		len = strlen(s);
		memcpy(out + *i, s, len);
		*i += len;
	}
	else
	{
		memcpy(out + *i, "(null)", 6);
		*i += 6;
	}
}

void	process_format_build(const char **p, char *out, size_t *i,
		va_list *ap)
{
	(*p)++;
	if (**p == 's')
		copy_string_arg(out, i, ap);
	else if (**p == '%')
		out[(*i)++] = '%';
	else
	{
		out[(*i)++] = '%';
		if (**p)
			out[(*i)++] = **p;
	}
	if (**p)
		(*p)++;
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_fprintf.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rfurlan- <rfurlan-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 14:48:43 by rfurlan-          #+#    #+#             */
/*   Updated: 2025/11/11 16:05:47 by rfurlan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

static char	*build_output(const char *format, va_list *ap, size_t needed)
{
	char		*out;
	const char	*p;
	size_t		i;

	out = malloc(needed + 1);
	if (!out)
		return (NULL);
	p = format;
	i = 0;
	while (*p)
	{
		if (*p == '%')
			process_format_build(&p, out, &i, ap);
		else
			out[i++] = *p++;
	}
	out[i] = '\0';
	return (out);
}

static int	write_and_free(char *out, int fd, size_t len)
{
	if (write(fd, out, len) < 0)
	{
		free(out);
		return (-1);
	}
	free(out);
	return ((int)len);
}

int	ft_fprintf(FILE *stream, const char *format, ...)
{
	va_list	ap;
	va_list	ap_copy;
	size_t	needed;
	char	*out;
	int		fd;

	if (!format)
		return (-1);
	fd = 2;
	if (stream != stderr)
		fd = 1;
	va_start(ap, format);
	va_copy(ap_copy, ap);
	needed = measure_format(format, &ap_copy);
	va_end(ap_copy);
	out = build_output(format, &ap, needed);
	va_end(ap);
	if (!out)
		return (-1);
	return (write_and_free(out, fd, needed));
}

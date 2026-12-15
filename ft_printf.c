/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaozhou <yaozhou@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:50:29 by yaozhou           #+#    #+#             */
/*   Updated: 2026/12/15 14:50:34 by yaozhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdarg.h>
#include <unistd.h>

static int	ft_checkcursor(const char *cursor, va_list *args)
{
	if (!*cursor)
		return (-1);
	else if (*cursor == '%')
		return ((int)write(1, "%", 1));
	else if (*cursor == 'c')
		return ((int)
			write(1, &(unsigned char){va_arg(*args, unsigned int)}, 1));
	else if (*cursor == 'd' || *cursor == 'i')
		return (ft_writenbr(va_arg(*args, int)));
	else if (*cursor == 'u')
		return (ft_writenbr(va_arg(*args, unsigned int)));
	else if (*cursor == 'p')
		return (ft_writehexadr((unsigned long long)va_arg(*args, void *)));
	else if (*cursor == 'x')
		return (ft_writehexlo((unsigned long long)va_arg(*args, unsigned int)));
	else if (*cursor == 'X')
		return (ft_writehexup((unsigned long long)va_arg(*args, unsigned int)));
	else if (*cursor == 's')
		return (ft_writestr(va_arg(*args, const char *)));
	return (-1);
}

int	ft_printf(const char *s, ...)
{
	va_list	args;
	int		written;
	int		result;

	if (!s)
		return (-1);
	va_start(args, s);
	written = 0;
	while (*s)
	{
		if (*s == '%')
			result = ft_checkcursor(++s, &args);
		else
			result = write(1, s, 1);
		if (result == -1)
			return (va_end(args), -1);
		written += result;
		s++;
	}
	return (va_end(args), written);
}

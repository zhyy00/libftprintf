#include "ft_printf.h"
#include <stdarg.h>
#include <unistd.h>

static int	ft_checkcursor(char *cursor, va_list *args)
{
	if (!*cursor)
		return (0);
	else if (*cursor == '%')
		return ((int)write(1, &"%", 1));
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
	char	*cursor;
	int		written;
	int		result;

	va_start(args, s);
	written = 0;
	cursor = (char *)s;
	while (*cursor)
	{
		if (*cursor == '%' && *(cursor + 1))
		{
			cursor++;
			result = ft_checkcursor(cursor, &args);
			if (result == -1)
				return (-1);
			written += result;
		}
		else if (write(1, cursor, 1) == -1)
			return (-1);
		else
			written++;
		cursor++;
	}
	return (va_end(args), written);
}

#include "ft_printf.h"
#include <unistd.h>

int	ft_writehexadr(unsigned long long n)
{
	if (n == 0)
		return ((int)write(1, "(nil)", 5));
	if (write(1, "0x", 2) == -1)
		return (-1);
	return (2 + ft_writehexlo(n));
}

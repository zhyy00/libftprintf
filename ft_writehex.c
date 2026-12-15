#include <unistd.h>

int	ft_writehexlo(unsigned long long n)
{
	int	written;

	written = 0;
	if (n / 16 > 0)
		written += ft_writehexlo(n / 16);
	if (write(1, &"0123456789abcdef"[n % 16], 1) == -1)
		return (-1);
	written++;
	return (written);
}

int	ft_writehexup(unsigned long long n)
{
	int	written;

	written = 0;
	if (n / 16 > 0)
		written += ft_writehexup(n / 16);
	if (write(1, &"0123456789ABCDEF"[n % 16], 1) == -1)
		return (-1);
	written++;
	return (written);
}

int	ft_writehexadr(unsigned long long n)
{
	if (n == 0)
		return ((int)write(1, "(nil)", 5));
	if (write(1, "0x", 2) == -1)
		return (-1);
	return (2 + ft_writehexlo(n));
}

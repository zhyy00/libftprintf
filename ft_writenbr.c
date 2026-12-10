#include <unistd.h>

int	ft_writenbr(long n)
{
	long long	nb;
	int			written;

	nb = (long long)n;
	written = 0;
	if (nb < 0)
	{
		written += (int)write(1, &"-", 1);
		nb = -nb;
	}
	if (nb / 10 > 0)
		written += ft_writenbr(nb / 10);
	if (write(1, &"0123456789"[nb % 10], 1) == -1)
		return (-1);
	written++;
	return (written);
}

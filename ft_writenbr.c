#include <unistd.h>

int	ft_writenbr(long n)
{
	long long	nb;
	int			written;
	int			result;

	nb = (long long)n;
	written = 0;
	if (nb < 0)
	{
		if ((int)write(1, "-", 1) == -1)
			return (-1);
		written++;
		nb = -nb;
	}
	if (nb / 10 > 0)
	{
		result = ft_writenbr(nb / 10);
		if (result == -1)
			return (-1);
		written += result;
	}
	if (write(1, &"0123456789"[nb % 10], 1) == -1)
		return (-1);
	return (written + 1);
}

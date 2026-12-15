/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_writehex.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaozhou <yaozhou@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:50:49 by yaozhou           #+#    #+#             */
/*   Updated: 2026/12/15 14:50:53 by yaozhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	ft_writehexlo(unsigned long long n)
{
	int	written;
	int	result;

	written = 0;
	if (n / 16 > 0)
	{
		result = ft_writehexlo(n / 16);
		if (result == -1)
			return (-1);
		written += result;
	}
	if (write(1, &"0123456789abcdef"[n % 16], 1) == -1)
		return (-1);
	return (written + 1);
}

int	ft_writehexup(unsigned long long n)
{
	int	written;
	int	result;

	written = 0;
	if (n / 16 > 0)
	{
		result = ft_writehexup(n / 16);
		if (result == -1)
			return (-1);
		written += result;
	}
	if (write(1, &"0123456789ABCDEF"[n % 16], 1) == -1)
		return (-1);
	return (written + 1);
}

int	ft_writehexadr(unsigned long long n)
{
	int	result;

	if (n == 0)
		return ((int)write(1, "(nil)", 5));
	if (write(1, "0x", 2) == -1)
		return (-1);
	result = ft_writehexlo(n);
	if (result == -1)
		return (-1);
	return (2 + result);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaozhou <yaozhou@student.42vienna.com      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:50:43 by yaozhou           #+#    #+#             */
/*   Updated: 2026/12/15 14:50:45 by yaozhou          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>

int	ft_printf(const char *s, ...);

int	ft_writenbr(long n);
int	ft_writestr(const char *s);

int	ft_writehexadr(unsigned long long n);
int	ft_writehexlo(unsigned long long n);
int	ft_writehexup(unsigned long long n);

#endif

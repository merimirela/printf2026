/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meivanov <meivanov@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:51:55 by meivanov          #+#    #+#             */
/*   Updated: 2026/12/03 22:25:48 by meivanov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(int c)
{
	unsigned char	uc;

	uc = c;
	if (write (1, &uc, 1) != 1)
		return (-1);
	return (1);
}

int	ft_putstr(const	char *s)
{
	long	len;

	len = 0;
	if (!s)
		s = "(null)";
	while (s[len] != '\0')
	{
		if (ft_putchar(s[len]) != 1)
			return (-1);
		len++;
	}
	return (len);
}

int	ft_putnbr_base(unsigned long n, const char *base, unsigned long len,
			int is_signed_flag)
{
	int	total;
	int	written;

	total = 0;
	written = 0;
	if (is_signed_flag && (long)n < 0)
	{
		if (ft_putchar('-') < 0)
			return (-1);
		written = ft_putnbr_base(-n, base, len, 0);
		if (written < 0)
			return (-1);
		return (written + 1);
	}
	if (n >= len)
		total = ft_putnbr_base(n / len, base, len, 0);
	if (total < 0)
		return (-1);
	written = ft_putchar(base[n % len]);
	if (written < 0)
		return (-1);
	return (total + written);
}

int	ft_putptr(void *ptr)
{
	int	count;
	int	ret;

	if (!ptr)
		return (ft_putstr("(nil)"));
	count = ft_putstr("0x");
	if (count < 0)
		return (-1);
	ret = ft_putnbr_base((unsigned long)ptr, "0123456789abcdef", 16, 0);
	if (ret < 0)
		return (-1);
	return (count + ret);
}

int	ft_put_u_or_hex(unsigned int u, int flag)
{
	if (flag == 3)
		return (ft_putnbr_base(u, "0123456789", 10, 0));
	if (flag == 0)
		return (ft_putnbr_base(u, "0123456789abcdef", 16, 0));
	if (flag == 1)
		return (ft_putnbr_base(u, "0123456789ABCDEF", 16, 0));
	return (-1);
}

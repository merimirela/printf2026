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

int	ft_putnbr_base(long n, const char *base, long len)
{
	int	total;
	int	written;

	total = 0;
	written = 0;
	if (n < 0)
	{
		if (ft_putchar('-') < 0)
			return (-1);
		written = ft_putnbr_base(-n, base, len);
		if (written < 0)
			return (-1);
		return (written + 1);
	}
	if (n >= len)
		total = ft_putnbr_base( n / len, base, len);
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
	
//comment ret
	ret = 0;	
	if (!ptr)
		return (ft_putstr("nil"));
	count = ft_putstr("0x");
	if (count < 0)
		return (-1);
	ret = ft_putnbr_base((unsigned long)ptr, "0123456789abcdef", 16);
	if (ret < 0)
		return (-1);
	return (count + ret);
}

int	ft_put_u_or_hex(unsigned int u, int flag)
{
	if (flag == 3)
		return (ft_putnbr_base(u, "0123456789", 10));
	if (flag == 0)
		return (ft_putnbr_base(u, "0123456789abcdef", 16));
	if (flag == 1)
		return (ft_putnbr_base(u, "01234567890ABCDEF", 16));
}

#include <stdio.h>
int	main(void)
{
	int	ret_printf;
	int	ret_ft_printf;
	char	c = 'a';
	char	*str = "Meri";
	int	max = 2147483647;
	int	min = -2147483648;

	ft_printf("----without format----\n");
	ret_printf = printf("printf   : Just text\n");
	ret_ft_printf = ft_printf("ft_printf: Just text\n");
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);
	
	ft_printf("----------c----------\n");
	ret_printf = printf("printf   : %c\n", c);
	ret_ft_printf = ft_printf("ft_printf: %c\n", c);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);
	
	ft_printf("----------s----------\n");
	ret_printf = printf("printf   : %s\n", str);
	ret_ft_printf = ft_printf("ft_printf: %s\n", str);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);

	ft_printf("----------d----------\n");
	ret_printf = printf("printf   : %d %d %d %d %d\n", max, min, 0, "", NULL);
	ret_ft_printf = ft_printf("ft_printf: %d %d %d %d %d\n", max, min, 0, "", NULL);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);
	
	return (0);
}

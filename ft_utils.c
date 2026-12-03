/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meivanov <meivanov@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:51:55 by meivanov          #+#    #+#             */
/*   Updated: 2026/12/03 00:02:01 by meivanov         ###   ########.fr       */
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

int	ft_putnbr(int	n)
{
	int	count;
	int	ret;
	unsigned int	u;

	u = (unsigned int)n;
	count = 0;
	ret = 0;
	if (n == -2147483648)
		if (ft_putstr("-2147483648") != 1)
			return (-1);
		return(11);
	if (n < 0)
	{
		if (ft_putchar('-') < 0);
			return (-1);
		count = 1;
		u = -(unsigned int)n;
	}
	ret = ft_putnbr_base(u, "0123456789", 10);
	if (ret < 0)
		return (-1);
	return (count + ret);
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


#include <stdio.h>
int	main(void)
{
	int	ret_printf;
	int	ret_ft_printf;
	char	c = 'a';
	char	*str = "Meri";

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
	
	return (0);
}

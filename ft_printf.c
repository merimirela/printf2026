/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meivanov <meivanov@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:51:23 by meivanov          #+#    #+#             */
/*   Updated: 2026/12/04 22:34:41 by meivanov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>  
#include "ft_printf.h"

static int	ft_format(va_list *ap, const char c)
{
	if (c == 'c')
		return (ft_putchar(va_arg(*ap, int)));
	if (c == 's')
		return (ft_putstr(va_arg(*ap, char *)));
	if (c == 'p')
		return (ft_putptr(va_arg(*ap, void *)));
	if (c == 'd' || c == 'i')
		return (ft_putnbr_base(va_arg(*ap, int), "0123456789", 10, 1));
	if (c == 'u')
		return (ft_put_u_or_hex(va_arg (*ap, unsigned int), 3));
	if (c == 'x')
		return (ft_put_u_or_hex(va_arg (*ap, unsigned int), 0));
	if (c == 'X')
		return (ft_put_u_or_hex(va_arg (*ap, unsigned int), 1));
	if (c == '%')
		return (ft_putchar('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	long	i;
	long	len;
	long	ret;

	i = 0;
	len = 0;
	ret = 0;
	if (!format)
		return (-1);
	va_start(ap, format);
	while (format[i] != '\0' && ret >= 0)
	{
		if (format[i] == '%' && format[i + 1] != '\0')
			ret = ft_format(&ap, format[++i]);
		else
			ret = ft_putchar(format[i]);
		len = len + ret;
		i++;
	}
	va_end(ap);
	if (ret < 0)
		return (-1);
	return (len);
}

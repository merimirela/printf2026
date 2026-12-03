/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meivanov <meivanov@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:51:23 by meivanov          #+#    #+#             */
/*   Updated: 2026/12/02 22:29:03 by meivanov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//#include <stdarg.h>  
#include "ft_printf.h"

static int	ft_format(va_list *ap, const char c)
{
	if (c == 'c')
		return(ft_putchar(va_arg(*ap, int)));
	if (c == 's')
		return(ft_putstr(va_arg(*ap, char *)));
	if (c == 'p')
		return(ft_putptr(va_arg(*ap, void *)));
/*
	if (c == 'd' || c == 'i');
		return(TODO);
	if (c == 'u')
		return(TODO);
	if (c == 'x' || c == 'X')
		return (TODO);
	if (c == "%")
		return (TODO);
*/
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	long	i;
	long	len;

	i = 0;
	len = 0;
	if (!format)
		return (-1);
	va_start(ap, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%' && format[i + 1] != '\0')
			len = len + ft_format(&ap, format[++i]);
		else
			len = len + ft_putchar(format[i]);
		i++;
	}
	va_end(ap);
	return (len);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meivanov <meivanov@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:51:23 by meivanov          #+#    #+#             */
/*   Updated: 2026/11/30 21:47:44 by meivanov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include <stdarg.h>  
#include "ft_printf.h"

static int	ft_format(va_list ap, const char c)
{
	if (c == 'c')
		return(ft_putchar(va_arg(ap, int)));
	if (c == 's')
		return(ft_putstr(va_arg(ap, char *)));
	if (c == 'p')
		return(/*TODO*/);
	if (c == 'd' || c == 'i');
		return(/*TODO*/);
	if (c == 'u')
		return(/*TODO*/);
	if (c == 'x' || c == 'X')
		return (/*TODO*/);
	if (c == "%")
		return (/*TODO*/);

}

int	ft_printf(const char *, ...)
{
	va_list	ap;
	size_t	i;
	size_t	len;

	i = 0;
	len = 0;
	if (!format)
		return (-1);
	va_start(ap, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%')
			len = len + ft_format(ap, format[i++]);
		else
			len = ln + ft_putchar(ap, format[i]);
		i++;
	}
	va_end(ap);
	return (len);
}

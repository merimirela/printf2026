/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meivanov <meivanov@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:51:21 by meivanov          #+#    #+#             */
/*   Updated: 2026/12/04 21:18:34 by meivanov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	ft_putchar(int c);
int	ft_putstr(const	char *s);
int	ft_putnbr_base(unsigned long n, const char *base, unsigned long len,
		int n_is_signed_flag);
int	ft_putptr(void *ptr);
int	ft_put_u_or_hex(unsigned int u, int flag);

#endif
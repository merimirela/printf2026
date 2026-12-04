/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meivanov <meivanov@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:52:57 by meivanov          #+#    #+#             */
/*   Updated: 2026/12/04 18:16:00 by meivanov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
#include <stdio.h>
int	main(void)
{
	int	ret_printf;
	int	ret_ft_printf;
	char	*str = "Meri";

	ft_printf("----without format----\n");
	ret_printf = printf("printf   : Just text\n");
	ret_ft_printf = ft_printf("ft_printf: Just text\n");
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);
	
	ft_printf("----------c----------\n");
	ret_printf = printf("printf   : %c %c %c %c %c\n", 'A', '0', ' ', '\n', '\0');
	ret_ft_printf = ft_printf("ft_printf: %c %c %c %c %c\n", 'A', '0', ' ', '\n', '\0');
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);
	
	ft_printf("----------s----------\n");
	ret_printf = printf("printf   : %s %s %s %s\n", str, "", "a%db", (char *)NULL);
	ret_ft_printf = ft_printf("ft_printf: %s %s %s %s\n", str, "", "a%db", (char *)NULL);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);

	ft_printf("----------d----------\n");
	ret_printf = printf("printf   : %d %d %d %d %d %d %d\n", INT_MIN, INT_MAX, 0, -1, 9, 10, -10);
	ret_ft_printf = ft_printf("ft_printf: %d %d %d %d %d %d %d\n", INT_MIN, INT_MAX, 0, -1, 9, 10, -10);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);

	ft_printf("----------i----------\n");
	ret_printf = printf("printf   : %i %i %i %i %i %i %i\n", INT_MIN, INT_MAX, 0, -1, 9, 10, -10);
	ret_ft_printf = ft_printf("ft_printf: %i %i %i %i %i %i %i\n", INT_MIN, INT_MAX, 0, -1, 9, 10, -10);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);
	
	ft_printf("----------u----------\n");
	ret_printf = printf("printf   : %u %u %u %u %u \n",(unsigned int)INT_MAX+1, 0, 1, 10, UINT_MAX);
	ret_ft_printf = ft_printf("ft_printf: %u %u %u %u %u \n", (unsigned int)INT_MAX+1, 0, 1, 10, UINT_MAX);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);

	ft_printf("----------x----------\n");
	ret_printf = printf("printf   : %x %x %x %x %x %x %x\n", 0, 9, 'a', 'f', 10, 0xffffff, UINT_MAX);
	ret_ft_printf = ft_printf("ft_printf: %x %x %x %x %x %x %x\n", 0, 9, 'a', 'f', 10, 0xffffff, UINT_MAX);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);

	ft_printf("----------X----------\n");
	ret_printf = printf("printf   : %X %X %X %X %X %X %X\n", 0, 9, 'a', 'f', 10, 0xffffff, UINT_MAX);
	ret_ft_printf = ft_printf("ft_printf: %X %X %X %X %X %X %X\n", 0, 9, 'a', 'f', 10, 0xffffff, UINT_MAX);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);

	ft_printf("----------%----------\n");
	ret_printf = printf("printf   : %% %%%% %%d 100%%\n");
	ret_ft_printf = ft_printf("ft_printf: %% %%%% %%d 100%%\n");
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);

	ft_printf("-----cocktail mix-----\n");
	ret_printf = printf("printf   : %c%s%d%i%u%x%X%p%%\n", 'A', "bc", -1, 2, 3u, 255u, 255u, (void *)0);
	ret_ft_printf = ft_printf("ft_printf: %c%s%d%i%u%x%X%p%%\n", 'A', "bc", -1, 2, 3u, 255u, 255u, (void *)0);
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);

	ft_printf("-----empty format-----\n");
	ret_printf = printf("");
	ret_ft_printf = ft_printf("");
	printf("Return Original : %d\n", ret_printf);
	printf("Return ft_printf: %d\n\n", ret_ft_printf);
	fflush(stdout);

	return (0);
}
*/
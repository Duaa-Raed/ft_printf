
#include "ft_printf.h"
#include <stdio.h>
#include <limits.h>

int	main(void)
{
	int count;
	printf("===== ORIGINAL =====\n");
	printf("INT_MIN: %d\n", INT_MIN);
	printf("INT_MAX: %d\n", INT_MAX);
	printf("Zero: %d\n", 0);
	printf("Negative: %d\n", -42);
	printf("NULL string: %s\n", (char *)NULL);
	printf("NULL pointer: %p\n", NULL);
	printf("Unsigned: %u\n", 0);
	printf("Hex: %x %X\n", 42, 42);
	printf("Percent: %%\n");

	printf("\n===== FT_PRINTF =====\n");
	ft_printf("INT_MIN: %d\n", INT_MIN);
	ft_printf("INT_MAX: %d\n", INT_MAX);
	ft_printf("Zero: %d\n", 0);
	ft_printf("Negative: %d\n", -42);
	ft_printf("NULL string: %s\n", (char *)NULL);
	ft_printf("NULL pointer: %p\n", NULL);
	ft_printf("Unsigned: %u\n", 0);
	ft_printf("Hex: %x %X\n", 42, 42);
	ft_printf("Percent: %%\n");

	count = ft_printf("Test: %a\n");
	return (0);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>

int _is_duplicate(char c, char *base);
int _is_unauthorized_char(char c);
int _base_is_correct(char *str);
void _skip_whitespace(char *str);
int _count_sign(char *str);
void _skip_sign(char *str);
int _find_index(char c, char *str);
int ft_atoi_base(char *str, char *base);

int main(void)
{
	printf("\n--- ft_atoi_base ---\n");

	printf("\n--- Decimal ---\n");
	printf("23 %i\n", ft_atoi_base("23", "0123456789"));
	printf("0 %i\n", ft_atoi_base("0", "0123456789"));
	printf("42 %i\n", ft_atoi_base("42", "0123456789"));
	printf("123456 %i\n", ft_atoi_base("123456", "0123456789"));
	printf("42 %i\n", ft_atoi_base("00042", "0123456789"));

	printf("\n--- White spaces ---\n");
	printf("2 %i\n", ft_atoi_base("      2", "0123456789"));
	printf("42 %i\n", ft_atoi_base("\t42", "0123456789"));
	printf("42 %i\n", ft_atoi_base("\n42", "0123456789"));
	printf("42 %i\n", ft_atoi_base("\v\f\r\t 42", "0123456789"));
	printf("-42 %i\n", ft_atoi_base("   -42", "0123456789"));
	printf("0 %i\n", ft_atoi_base("    ", "0123456789"));

	printf("\n--- Signs ---\n");
	printf("-2 %i\n", ft_atoi_base("-2", "0123456789"));
	printf("2 %i\n", ft_atoi_base("+2", "0123456789"));
	printf("42 %i\n", ft_atoi_base("--42", "0123456789"));
	printf("-42 %i\n", ft_atoi_base("---42", "0123456789"));
	printf("42 %i\n", ft_atoi_base("+-+-42", "0123456789"));
	printf("-42 %i\n", ft_atoi_base("--+-42", "0123456789"));
	printf("42 %i\n", ft_atoi_base("++++42", "0123456789"));
	printf("0 %i\n", ft_atoi_base("- 42", "0123456789"));
	printf("0 %i\n", ft_atoi_base("+-", "0123456789"));

	printf("\n--- Binary ---\n");
	printf("2 %i\n", ft_atoi_base("10", "01"));
	printf("10 %i\n", ft_atoi_base("1010", "01"));
	printf("21 %i\n", ft_atoi_base("010101", "01"));
	printf("255 %i\n", ft_atoi_base("11111111", "01"));
	printf("-10 %i\n", ft_atoi_base("-1010", "01"));
	printf("42 %i\n", ft_atoi_base("101010", "01"));

	printf("\n--- Octal ---\n");
	printf("8 %i\n", ft_atoi_base("10", "01234567"));
	printf("63 %i\n", ft_atoi_base("77", "01234567"));
	printf("64 %i\n", ft_atoi_base("100", "01234567"));
	printf("-63 %i\n", ft_atoi_base("-77", "01234567"));

	printf("\n--- Hexadecimal ---\n");
	printf("10 %i\n", ft_atoi_base("A", "0123456789ABCDEF"));
	printf("15 %i\n", ft_atoi_base("F", "0123456789ABCDEF"));
	printf("16 %i\n", ft_atoi_base("10", "0123456789ABCDEF"));
	printf("255 %i\n", ft_atoi_base("FF", "0123456789ABCDEF"));
	printf("255 %i\n", ft_atoi_base("ff", "0123456789abcdef"));
	printf("4095 %i\n", ft_atoi_base("FFF", "0123456789ABCDEF"));
	printf("-255 %i\n", ft_atoi_base("-FF", "0123456789ABCDEF"));

	printf("\n--- Custom bases ---\n");
	printf("1 %i\n", ft_atoi_base("O", "PONEYVIF"));
	printf("8 %i\n", ft_atoi_base("OP", "PONEYVIF"));
	printf("63 %i\n", ft_atoi_base("FF", "PONEYVIF"));
	printf("5 %i\n", ft_atoi_base("BAB", "AB"));
	printf("10 %i\n", ft_atoi_base("BABA", "AB"));
	printf("10 %i\n", ft_atoi_base("101", "012"));

	printf("\n--- Invalid characters ---\n");
	printf("42 %i\n", ft_atoi_base("42abc", "0123456789"));
	printf("0 %i\n", ft_atoi_base("abc42", "0123456789"));
	printf("42 %i\n", ft_atoi_base("42 12", "0123456789"));
	printf("42 %i\n", ft_atoi_base("42-12", "0123456789"));
	printf("42 %i\n", ft_atoi_base("42+12", "0123456789"));
	printf("5 %i\n", ft_atoi_base("101210", "01"));
	printf("255 %i\n", ft_atoi_base("FFG", "0123456789ABCDEF"));
	printf("0 %i\n", ft_atoi_base("", "0123456789"));

	printf("\n--- Invalid bases ---\n");
	printf("0 %i\n", ft_atoi_base("42", ""));
	printf("0 %i\n", ft_atoi_base("42", "0"));
	printf("0 %i\n", ft_atoi_base("42", "01234567890"));
	printf("0 %i\n", ft_atoi_base("42", "0123456789+"));
	printf("0 %i\n", ft_atoi_base("42", "0123456789-"));
	printf("0 %i\n", ft_atoi_base("42", "0123456789 "));
	printf("0 %i\n", ft_atoi_base("42", "0123456789\t"));
	printf("0 %i\n", ft_atoi_base("42", "0123456789\n"));
	printf("0 %i\n", ft_atoi_base("42", "0123456789\f"));
	printf("0 %i\n", ft_atoi_base("42", "oooooo"));
	printf("0 %i\n", ft_atoi_base("42", "loooooo"));

	printf("\n--- Integer limits ---\n");
	printf("2147483647 %i\n",
		ft_atoi_base("2147483647", "0123456789"));
	printf("-2147483648 %i\n",
		ft_atoi_base("-2147483648", "0123456789"));
	printf("2147483647 %i\n",
		ft_atoi_base("7FFFFFFF", "0123456789ABCDEF"));
	printf("-2147483648 %i\n",
		ft_atoi_base("-80000000", "0123456789ABCDEF"));

}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>

int _is_duplicate(char c, char *base);
int _is_white_space(char c);

int main(void)
{
	printf("is_duplicate\n");
	printf("%i\n", _is_duplicate('u', "42"));
	printf("%i\n", _is_duplicate('4', "4232323"));
	printf("%i\n", _is_duplicate('4', "2324323"));
	printf("%i\n", _is_duplicate('4', "2323234"));

	printf("is_white_space\n");
	printf("%i\n",_is_white_space(' '));
	printf("%i\n",_is_white_space('t'));
	printf("%i\n",_is_white_space('\f'));
	
	
	return (0);

}
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include "read_integer.h"

#define BUFFER_SIZE 100

bool read_integer(int min, int max, int *result)
{
	char buffer[BUFFER_SIZE];
	char *end;
	long number;

	while (true)
	{
		if (fgets(buffer, sizeof buffer, stdin) == NULL)
		{
			printf("Invalid input\n");
			return false;
		}

		errno = 0;

		number = strtol(buffer, &end, 10);

		if (end == buffer || errno == ERANGE)
		{
			printf("Invalid input\n");
			continue;
		}

		while (isspace((unsigned char)*end))
		{
			end++;
		}

		if (*end != '\0')
		{
			printf("Unexpected character detected.\n");
			continue;
		}

		if (number < min || number > max)
		{
			printf("Number must be between %d and %d\n", min, max);
			continue;
		}

		*result = (int)number;

		return true;
	}
}

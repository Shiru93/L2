#include <stdio.h>

#ifndef N
#define N 6000000
#endif

int est_premier(int n)
{
	if (n < 2)
		return 0;
	for (int d = 2; (long) d * d <= n; ++d)
		if (n % d == 0)
			return 0;
	return 1;
}

int main(void)
{
	long c = 0;
	for (int n = 0; n < N; ++n)
		c += est_premier(n);
	printf("%ld\n", c);
	return 0;
}

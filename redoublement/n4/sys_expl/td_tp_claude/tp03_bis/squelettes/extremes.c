#include <stdio.h>
#include <stdlib.h>

#define N 20

int minimum(const int *t, int n)
{
	int m = t[0];
	for (int i = 1; i < n; ++i)
		if (t[i] < m)
			m = t[i];
	return m;
}

int maximum(const int *t, int n)
{
	int m = t[0];
	for (int i = 1; i < n; ++i)
		if (t[i] > m)
			m = t[i];
	return m;
}

int main(void)
{
	int t[N];
	for (int i = 0; i < N; ++i)
		t[i] = (i * 7919) % 101;
	printf("min %d, max %d\n", minimum(t, N), maximum(t, N));
	return 0;
}

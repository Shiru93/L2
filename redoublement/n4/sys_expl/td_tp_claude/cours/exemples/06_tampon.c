#include <stdio.h>
#include <unistd.h>

int main(void)
{
	printf("un ");
	if (write(1, "deux ", 5) < 0)
		return 1;
	printf("trois\n");
	return 0;
}

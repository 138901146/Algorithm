#include<stdio.h>

int main(void)
{
	int N, count=2;

	scanf("%d", &N);

	for(int i=1;i<N;++i)
		count*=3;

	printf("%d", count);
	return 0;
}
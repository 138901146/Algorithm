#include<stdio.h>

int main(void)
{
	long long N, M;

	scanf("%lld%lld", &N, &M);

	--N;
	++M;

	printf("Can%s win", N%M?"":"\'t");
	return 0;
}
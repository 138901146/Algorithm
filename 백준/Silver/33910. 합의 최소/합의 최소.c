#include<stdio.h>
#include<malloc.h>

int main(void)
{
	int N, *A=NULL, min;
	long long sum=0;

	scanf("%d", &N);

	A=(int *)malloc(N*sizeof(int));
	for(int i=0;i<N;++i)
		scanf("%d", &A[i]);

	sum=min=A[N-1];
	for(int i=N-2;0<=i;--i)
	{
		min=A[i]<min?A[i]:min;
		sum+=min;
	}

	printf("%lld", sum);
	free(A);
	return 0;
}
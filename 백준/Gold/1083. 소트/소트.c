#include<stdio.h>
#include<malloc.h>

int main(void)
{
	int N, *A=NULL, S;

	scanf("%d", &N);

	A=(int *)malloc(N*sizeof(int));
	for(int i=0;i<N;++i)
		scanf("%d", &A[i]);

	scanf("%d", &S);

	for(int i=0;i<N;++i)
	{
		int max_index=i;

		for(int j=0;i+j<N&&j<=S;++j)
			max_index=A[max_index]<A[i+j]?i+j:max_index;

		S-=max_index-i;
		for(int j=max_index;i<j;--j)
		{
			int temp=A[j-1];
			A[j-1]=A[j];
			A[j]=temp;
		}
	}

	for(int i=0;i<N;++i)
		printf("%d ", A[i]);
	free(A);
	return 0;
}
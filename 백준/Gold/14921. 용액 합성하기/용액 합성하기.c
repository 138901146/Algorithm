#include<stdio.h>
#include<malloc.h>

int abs(int x)
{
	return x<0?-x:x;
}

int main(void)
{
	int N, *A=NULL, B, left=0, right;

	scanf("%d", &N);

	A=(int *)malloc(N*sizeof(int));
	for(int i=0;i<N;++i)
		scanf("%d", &A[i]);

	right=N-1;
	B=A[left]+A[right];

	while(left<right&&B)
	{
		B=abs(B)<abs(A[left]+A[right])?B:A[left]+A[right];

		if(A[left]+A[right]<0)
			++left;
		else
			--right;
	}

	printf("%d", B);
	free(A);
	return 0;
}
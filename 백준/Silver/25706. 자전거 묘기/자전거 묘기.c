#include<stdio.h>
#include<malloc.h>

int main(void)
{
	int N, *h=NULL, *step=NULL;

	scanf("%d", &N);

	h=(int *)malloc(N*sizeof(int));
	step=(int *)calloc(N,sizeof(int));
	for(int i=0;i<N;++i)
		scanf("%d", &h[i]);

	for(int i=N-1;0<=i;--i)
		if(N<=i+h[i]+1)
			step[i]=1;
		else
			step[i]=step[i+h[i]+1]+1;

	for(int i=0;i<N;++i)
		printf("%d ", step[i]);

	free(h);
	free(step);
	return 0;
}
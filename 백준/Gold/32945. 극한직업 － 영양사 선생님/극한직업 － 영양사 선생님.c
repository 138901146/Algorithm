#include<stdio.h>
#include<stdlib.h>

int compare(const void *x,const void *y)
{
	return *(int *)x<*(int *)y?1:-1;
}

int main(void)
{
	int N, *b=NULL, *time_table=NULL, max=0;

	scanf("%d", &N);

	b=(int *)malloc(N*sizeof(int));
	for(int i=0;i<N;++i)
		scanf("%d", &b[i]);
	qsort((void *)b,(size_t)N,sizeof(int),compare);

	time_table=(int *)calloc(N+1,sizeof(int));
	for(int i=0;i<N;++i)
	{
		time_table[i+1]+=time_table[i]+1;
		if(i+1+b[i]<=N)
			--time_table[i+1+b[i]];

		max=time_table[i+1]<max?max:time_table[i+1];
	}

	printf("%d", max);
	free(b);
	free(time_table);
	return 0;
}
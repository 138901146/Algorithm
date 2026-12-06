#include<stdio.h>
#include<stdlib.h>

int ascending(const void *x,const void *y)
{
	return *(int *)x<*(int *)y?-1:1;
}

int descending(const void *x,const void *y)
{
	return *(int *)x<*(int *)y?1:-1;
}

int main(void)
{
	int N, M, location, plus[50]={0}, minus[50]={0}, walk=0, plus_count=0, minus_count=0;

	scanf("%d%d", &N, &M);

	for(int i=0;i<N;++i)
	{
		scanf("%d", &location);

		if(0<location)
			plus[plus_count++]=location;
		else
			minus[minus_count++]=location;
	}

	qsort((void *)plus,(size_t)plus_count,sizeof(int),descending);
	qsort((void *)minus,(size_t)minus_count,sizeof(int),ascending);

	if(abs(plus[0])<abs(minus[0]))
	{
		for(int i=0;i<plus_count;i+=M)
			walk+=plus[i]<<1;
		walk-=minus[0];
		for(int i=M;i<minus_count;i+=M)
			walk-=minus[i]<<1;
	}
	else
	{
		walk+=plus[0];
		for(int i=M;i<plus_count;i+=M)
			walk+=plus[i]<<1;
		for(int i=0;i<minus_count;i+=M)
			walk-=minus[i]<<1;
	}

	printf("%d", walk);
	return 0;
}
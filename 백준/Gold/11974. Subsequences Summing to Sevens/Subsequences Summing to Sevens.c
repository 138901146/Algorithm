#include<stdio.h>
#include<malloc.h>

int main(void)
{
	int N, *prefix_sum=NULL, remain[7][2]={0}, max=0;

	scanf("%d", &N);

	prefix_sum=(int *)calloc(N+1,sizeof(int));
	for(int i=1;i<=N;++i)
		scanf("%d", &prefix_sum[i]);

	for(int i=1;i<=N;++i)
	{
		prefix_sum[i]=(prefix_sum[i]+prefix_sum[i-1])%7;
		if(prefix_sum[i]&&!remain[prefix_sum[i]][0])
			remain[prefix_sum[i]][0]=i;
		remain[prefix_sum[i]][1]=i;
	}

	for(int i=0;i<7;++i)
		max=remain[i][1]-remain[i][0]<max?max:remain[i][1]-remain[i][0];

	printf("%d", max);
	return 0;
}
#include<stdio.h>

#define MOD 1000000003

int main(void)
{
	int N, K, current=0, next=1, count[1000][2][2]={0};

	scanf("%d", &N);
	scanf("%d", &K);

	if(K==1)
	{
		printf("%d", N);
		return 0;
	}
	else if(N<=K*2)
	{
		printf("%d", N<K*2?0:2);
		return 0;
	}

	count[0][0][0]=1;
	for(int i=1;i<N;++i)
	{
		count[i][0][0]=1;
		count[i][1][0]=i;
	}

	while(--K)
	{
		for(int i=0;i<N;++i)
			count[i][0][next]=count[i][1][next]=0;

		for(int i=2;i<N-1;++i)
		{
			count[i][0][next]=(count[i-1][0][next]+count[i-2][0][current])%MOD;
			count[i][1][next]=(count[i-1][1][next]+count[i-2][1][current])%MOD;
		}
		count[N-1][0][next]=count[N-2][0][next];
		count[N-1][1][next]=(count[N-2][1][next]+count[N-3][1][current])%MOD;

		current^=1;
		next^=1;
	}

	printf("%d", (count[N-1][0][current]+count[N-1][1][current])%MOD);
	return 0;
}
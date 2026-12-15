#include<stdio.h>
#include<malloc.h>

#define MOD 1000000007

int main(void)
{
	int N, M, *skill=NULL;

	scanf("%d%d", &N, &M);

	skill=(int *)calloc(N+1,sizeof(int));

	for(int i=0;i<(N+1<M?N+1:M);++i)
		skill[i]=1;
	for(int i=M;i<=N;++i)
		skill[i]=(skill[i-1]+skill[i-M])%MOD;

	printf("%d", skill[N]);

	free(skill);
	return 0;
}
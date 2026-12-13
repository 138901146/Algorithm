#include<stdio.h>
#include<malloc.h>

#define MOD 1000000007

int main(void)
{
	int N, M;
	char **matrix=NULL;
	long long **front=NULL, **rear=NULL, answer=0;

	scanf("%d%d", &N, &M);

	matrix=(char **)malloc((N+2)*sizeof(char *));
	front=(long long **)malloc((N+2)*sizeof(long long *));
	rear=(long long **)malloc((N+2)*sizeof(long long *));

	front[0]=(long long *)calloc(M+2,sizeof(long long));
	rear[0]=(long long *)calloc(M+2,sizeof(long long));
	for(int i=1;i<=N;++i)
	{
		matrix[i]=(char *)calloc(M+2,sizeof(char));
		front[i]=(long long *)calloc(M+2,sizeof(long long));
		rear[i]=(long long *)calloc(M+2,sizeof(long long));

		scanf("%s", matrix[i]+1);
	}
	front[N+1]=(long long *)calloc(M+2,sizeof(long long));
	rear[N+1]=(long long *)calloc(M+2,sizeof(long long));

	for(int i=N;i;--i)
		for(int j=M;j;--j)
			rear[i][j]=(rear[i+1][j]+rear[i][j+1]-rear[i+1][j+1]+(matrix[i][j]=='M'))%MOD;
	for(int i=1;i<=N;++i)
		for(int j=1;j<=M;++j)
		{
			front[i][j]=(front[i-1][j]+front[i][j-1]-front[i-1][j-1]+(matrix[i][j]=='E'))%MOD;

			if(matrix[i][j]=='S')
				answer=(answer+front[i][j]*rear[i][j])%MOD;
		}

	printf("%lld", answer);

	free(front[0]);
	free(rear[0]);
	for(int i=1;i<=N;++i)
	{
		free(matrix[i]);
		free(front[i]);
		free(rear[i]);
	}
	free(front[N+1]);
	free(rear[N+1]);
	free(matrix);
	free(front);
	free(rear);
	return 0;
}
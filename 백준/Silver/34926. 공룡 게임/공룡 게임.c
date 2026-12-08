#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

int main(void)
{
	int N, K;
	char *map=NULL;
	bool *reachable=NULL;

	scanf("%d%d", &N, &K);

	map=(char *)calloc(N+1,sizeof(char));
	scanf("%s", map);

	reachable=(bool *)calloc(N,sizeof(bool));

	reachable[0]=true;

	for(int i=0;i<N;++i)
		if(reachable[i])
		{
			if(i+1<N&&map[i+1]=='_')
				reachable[i+1]=true;
			if(i+K<N&&map[i+K]=='_')
				reachable[i+K]=true;
		}

	printf("%s", reachable[N-1]?"YES":"NO");

	free(reachable);
	free(map);
	return 0;
}
#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

#define INF 9999999999

typedef struct
{
	int A, B, C;
}
bus;

int main(void)
{
	int N, M;
	long long *min=NULL;
	bus *route=NULL;
	bool loop=false, updated;

	scanf("%d%d", &N, &M);

	route=(bus *)malloc(M*sizeof(bus));
	for(int i=0;i<M;++i)
		scanf("%d%d%d", &route[i].A, &route[i].B, &route[i].C);

	min=(long long *)malloc((N+1)*sizeof(long long));
	for(int i=2;i<=N;++i)
		min[i]=INF;
	min[1]=0;

	for(int v=0;v<N;++v)
	{
		updated=false;

		for(int e=0;e<M;++e)
			if(min[route[e].A]!=INF&&min[route[e].A]+route[e].C<min[route[e].B])
			{
				min[route[e].B]=min[route[e].A]+route[e].C;
				updated=true;
			}

		if(!updated)
			break;
		else if(v==N-1)
			loop=true;
	}

	if(loop||min[1]<0)
		printf("-1");
	else
		for(int i=2;i<=N;++i)
			printf("%lld\n", min[i]==INF?-1:min[i]);

	free(min);
	free(route);
	return 0;
}
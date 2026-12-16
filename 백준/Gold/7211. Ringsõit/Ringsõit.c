#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct
{
	int X, Y, cost;
}
edge;

int *parent=NULL;

int compare(const void *x,const void *y)
{
	return ((edge *)x)->cost<((edge *)y)->cost?-1:1;
}

int find_parent(int x)
{
	if(parent[x]==x)
		return x;

	return parent[x]=find_parent(parent[x]);
}

bool connect_city(int x,int y)
{
	int parent_x=find_parent(x), parent_y=find_parent(y);

	if(parent_x==parent_y)
		return false;

	parent[parent_y]=parent_x;
	return true;
}

int main(void)
{
	int N, M, K, count=0;
	long long cost=0;
	edge *road=NULL;

	scanf("%d%d%d", &N, &M, &K);

	road=(edge *)malloc((M+K)*sizeof(edge));

	for(int i=0;i<M;++i)
	{
		scanf("%d%d%d", &road[i].X, &road[i].Y, &road[i].cost);
		cost-=road[i].cost;
	}
	for(int i=0;i<K;++i)
		scanf("%d%d%d", &road[i+M].X, &road[i+M].Y, &road[i+M].cost);

	parent=(int *)malloc((N+1)*sizeof(int));
	for(int i=1;i<=N;++i)
		parent[i]=i;

	qsort((void *)road,(size_t)M+K,sizeof(edge),compare);
	for(int i=0;i<M+K&&count<N-1;++i)
		if(connect_city(road[i].X,road[i].Y))
		{
			cost+=road[i].cost;
			++count;
		}

	printf("%lld", cost<0?0:cost);
	free(road);
	free(parent);
	return 0;
}
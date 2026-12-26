#include<stdio.h>
#include<malloc.h>

#define INF 999999999999999

typedef struct
{
	int u, v, w;
}
edge;

typedef struct
{
	int vertex;
	long long weight;
}
node;

int size=1, capacity;
node *pq=NULL;

node pop(void)
{
	int index=1;

	pq[0]=pq[1];
	pq[1]=pq[--size];

	while(index<size)
	{
		int left=index<<1, right=left|1, next=right<size?pq[left].weight<pq[right].weight?left:right:left<size?left:index;

		if(pq[index].weight<=pq[next].weight)
			break;

		node temp=pq[index];
		pq[index]=pq[next];
		pq[next]=temp;
		index=next;
	}

	return pq[0];
}

void push(node data)
{
	int index=size;

	if(size==capacity)
	{
		capacity<<=1;
		pq=realloc(pq,capacity*sizeof(node));
	}

	pq[size++]=data;

	while(1<index)
	{
		int next=index>>1;

		if(pq[next].weight<=pq[index].weight)
			break;

		pq[0]=pq[index];
		pq[index]=pq[next];
		pq[next]=pq[0];
		index=next;
	}
}

int main(void)
{
	int N, M, X, Y, Z, *adjacent_list_count=NULL, P, mid;
	long long min=INF;
	node *x=NULL, *z=NULL, **adjacent_list=NULL;
	edge *road=NULL;

	scanf("%d%d", &N, &M);

	road=(edge *)malloc(M*sizeof(edge));
	adjacent_list=(node **)malloc((N+1)*sizeof(node *));
	adjacent_list_count=(int *)calloc(N+1,sizeof(int));

	for(int i=0;i<M;++i)
	{
		scanf("%d%d%d", &road[i].u, &road[i].v, &road[i].w);
		++adjacent_list_count[road[i].u];
		++adjacent_list_count[road[i].v];
	}

	scanf("%d%d", &X, &Z);

	for(int i=1;i<=N;++i)
	{
		adjacent_list[i]=(node *)malloc(adjacent_list_count[i]*sizeof(node));
		adjacent_list_count[i]=0;
	}

	for(int i=0;i<M;++i)
	{
		adjacent_list[road[i].u][adjacent_list_count[road[i].u]].vertex=road[i].v;
		adjacent_list[road[i].u][adjacent_list_count[road[i].u]++].weight=road[i].w;
		adjacent_list[road[i].v][adjacent_list_count[road[i].v]].vertex=road[i].u;
		adjacent_list[road[i].v][adjacent_list_count[road[i].v]++].weight=road[i].w;
	}
	free(road);

	capacity=M;
	pq=(node *)malloc(capacity*sizeof(node));
	x=(node *)malloc((N+1)*sizeof(node));
	z=(node *)malloc((N+1)*sizeof(node));

	for(int i=1;i<=N;++i)
	{
		x[i].vertex=z[i].vertex=i;
		x[i].weight=z[i].weight=INF;
	}
	x[X].weight=0;
	z[Z].weight=0;

	push(x[X]);
	while(1<size)
	{
		node current=pop();

		if(current.weight!=x[current.vertex].weight)
			continue;

		for(int i=0;i<adjacent_list_count[current.vertex];++i)
		{
			node next=adjacent_list[current.vertex][i];

			if(current.weight+next.weight<x[next.vertex].weight)
			{
				x[next.vertex].weight=current.weight+next.weight;
				push(x[next.vertex]);
			}
		}
	}

	push(z[Z]);
	while(1<size)
	{
		node current=pop();

		if(current.weight!=z[current.vertex].weight)
			continue;

		for(int i=0;i<adjacent_list_count[current.vertex];++i)
		{
			node next=adjacent_list[current.vertex][i];

			if(current.weight+next.weight<z[next.vertex].weight)
			{
				z[next.vertex].weight=current.weight+next.weight;
				push(z[next.vertex]);
			}
		}
	}

	scanf("%d", &P);
	for(int i=0;i<P;++i)
	{
		scanf("%d", &mid);
		if(x[mid].weight!=INF&&z[mid].weight!=INF&&x[mid].weight+z[mid].weight<min)
			min=x[mid].weight+z[mid].weight;
	}

	printf("%lld", min==INF?-1:min);

	for(int i=1;i<=N;++i)
		free(adjacent_list[i]);
	free(adjacent_list);
	free(adjacent_list_count);
	free(pq);
	free(x);
	free(z);
	return 0;
}
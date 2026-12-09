#include<stdio.h>
#include<malloc.h>

#define INF 999999999

typedef struct
{
	int u, v, w;
}
edge;

typedef struct
{
	int vertex, weight;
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
	int N, M, X, Y, Z, *adjacent_list_count=NULL, xy, yz, xz;
	node *distance=NULL, **adjacent_list=NULL;
	edge *road=NULL;

	scanf("%d%d", &N, &M);

	road=(edge *)malloc(M*sizeof(edge));
	adjacent_list=(node **)malloc((N+1)*sizeof(node *));
	adjacent_list_count=(int *)calloc(N+1,sizeof(int));

	for(int i=0;i<M;++i)
	{
		scanf("%d%d%d", &road[i].u, &road[i].v, &road[i].w);
		++adjacent_list_count[road[i].u];
	}

	scanf("%d%d%d", &X, &Y, &Z);

	for(int i=1;i<=N;++i)
	{
		adjacent_list[i]=(node *)malloc(adjacent_list_count[i]*sizeof(node));
		adjacent_list_count[i]=0;
	}

	for(int i=0;i<M;++i)
	{
		adjacent_list[road[i].u][adjacent_list_count[road[i].u]].vertex=road[i].v;
		adjacent_list[road[i].u][adjacent_list_count[road[i].u]++].weight=road[i].w;
	}
	free(road);

	capacity=M;
	pq=(node *)malloc(capacity*sizeof(node));
	distance=(node *)malloc((N+1)*sizeof(node));

	for(int i=1;i<=N;++i)
	{
		distance[i].vertex=i;
		distance[i].weight=INF;
	}
	distance[X].weight=0;

	push(distance[X]);
	while(1<size)
	{
		node current=pop();

		if(current.weight!=distance[current.vertex].weight)
			continue;

		for(int i=0;i<adjacent_list_count[current.vertex];++i)
		{
			node next=adjacent_list[current.vertex][i];

			if(current.weight+next.weight<distance[next.vertex].weight)
			{
				distance[next.vertex].weight=current.weight+next.weight;
				push(distance[next.vertex]);
			}
		}
	}

	xy=distance[Y].weight;

	for(int i=1;i<=N;++i)
		distance[i].weight=INF;
	distance[Y].weight=0;

	push(distance[Y]);
	while(1<size)
	{
		node current=pop();

		if(current.weight!=distance[current.vertex].weight)
			continue;

		for(int i=0;i<adjacent_list_count[current.vertex];++i)
		{
			node next=adjacent_list[current.vertex][i];

			if(current.weight+next.weight<distance[next.vertex].weight)
			{
				distance[next.vertex].weight=current.weight+next.weight;
				push(distance[next.vertex]);
			}
		}
	}
	yz=distance[Z].weight;

	adjacent_list_count[Y]=0;

	for(int i=1;i<=N;++i)
		distance[i].weight=INF;
	distance[X].weight=0;

	push(distance[X]);
	while(1<size)
	{
		node current=pop();

		if(current.weight!=distance[current.vertex].weight)
			continue;

		for(int i=0;i<adjacent_list_count[current.vertex];++i)
		{
			node next=adjacent_list[current.vertex][i];

			if(current.weight+next.weight<distance[next.vertex].weight)
			{
				distance[next.vertex].weight=current.weight+next.weight;
				push(distance[next.vertex]);
			}
		}
	}
	xz=distance[Z].weight;

	printf("%d %d", xy==INF||yz==INF?-1:xy+yz, xz==INF?-1:xz);

	for(int i=1;i<=N;++i)
		free(adjacent_list[i]);
	free(adjacent_list);
	free(adjacent_list_count);
	free(distance);
	free(pq);
	return 0;
}
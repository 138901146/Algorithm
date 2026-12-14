#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

#define INF 1000000000

typedef struct
{
	int dst, cost, pass;
}
node;

typedef struct
{
	int src;
	node path;
}
edge;

node *pq=NULL;
int size=1, capacity;

bool is_prior(node x,node y)
{
	if(x.pass<y.pass)
		return true;
	else if(y.pass<x.pass)
		return false;
	else if(x.cost<=y.cost)
		return true;
	else
		return false;
}

void push(node data)
{
	int index=size++;

	if(size==capacity)
	{
		capacity<<=1;
		pq=realloc(pq,capacity*sizeof(node));
	}

	pq[index]=data;

	while(1<index)
	{
		int next=index>>1;

		if(is_prior(pq[next],pq[index]))
			break;

		pq[0]=pq[index];
		pq[index]=pq[next];
		pq[next]=pq[0];
		index=next;
	}
}

node pop(void)
{
	int index=1;

	pq[0]=pq[1];
	pq[1]=pq[--size];

	while(index<size)
	{
		int left=index<<1, right=left|1, next=right<size?is_prior(pq[left],pq[right])?left:right:left<size?left:index;

		if(is_prior(pq[index],pq[next]))
			break;

		node temp=pq[index];
		pq[index]=pq[next];
		pq[next]=temp;
		index=next;
	}

	return pq[0];
}

int main(void)
{
	int m, n, *path_count=NULL;
	node **path_list=NULL, *min=NULL;
	edge *link=NULL;

	scanf("%d%d", &m, &n);

	path_count=(int *)calloc(m,sizeof(int));
	link=(edge *)malloc(n*sizeof(edge));

	for(int i=0;i<n;++i)
	{
		scanf("%d%d%d", &link[i].src, &link[i].path.dst, &link[i].path.cost);
		++path_count[link[i].src];
	}

	path_list=(node **)malloc(m*sizeof(node *));
	min=(node *)malloc(m*sizeof(node));
	for(int i=0;i<m;++i)
	{
		path_list[i]=(node *)malloc(path_count[i]*sizeof(node));
		path_count[i]=0;
		min[i].dst=i;
		min[i].cost=INF;
		min[i].pass=INF;
	}

	for(int i=0;i<n;++i)
		path_list[link[i].src][path_count[link[i].src]++]=link[i].path;

	free(link);
	capacity=m+1;
	pq=(node *)malloc(capacity*sizeof(node));

	min[0].cost=min[0].pass=0;
	push(min[0]);
	while(1<size)
	{
		node current=pop();

		if(min[current.dst].cost!=current.cost)
			continue;

		for(int i=0;i<path_count[current.dst];++i)
		{
			node next=path_list[current.dst][i];

			next.pass=current.pass+1;
			next.cost+=current.cost;

			if(is_prior(next,min[next.dst]))
			{
				min[next.dst]=next;
				push(min[next.dst]);
			}
		}
	}

	printf("%d", min[1].cost);

	for(int i=0;i<m;++i)
		free(path_list[i]);
	free(path_list);
	free(path_count);
	free(min);
	free(pq);
	return 0;
}
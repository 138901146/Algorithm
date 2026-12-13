#include<stdio.h>
#include<malloc.h>

typedef struct
{
	int end, color, priority;
}
picture;

int size=1;
picture *pq=NULL;

void push(picture node)
{
	int index=size;

	pq[size++]=node;

	while(1<index)
	{
		int next=index>>1;

		if(pq[next].priority<pq[index].priority)
			break;

		pq[0]=pq[index];
		pq[index]=pq[next];
		pq[next]=pq[0];
		index=next;
	}
}

picture pop(void)
{
	int index=1;

	pq[0]=pq[1];
	pq[1]=pq[--size];

	while(index<size)
	{
		int left=index<<1, right=left|1, next=right<size?pq[left].priority<pq[right].priority?left:right:left<size?left:index;

		if(pq[index].priority<=pq[next].priority)
			break;

		picture temp=pq[index];
		pq[index]=pq[next];
		pq[next]=temp;
		index=next;
	}

	return pq[0];
}

int main(void)
{
	int N, Q, a, b, x, *range_count=NULL;
	picture **paper=NULL;

	scanf("%d%d", &N, &Q);

	paper=(picture **)malloc((N+1)*sizeof(picture *));
	range_count=(int *)calloc(N+1,sizeof(int));

	for(int i=0;i<Q;++i)
	{
		scanf("%d%d%d", &a, &b, &x);

		if(range_count[a])
			paper[a]=(picture *)realloc(paper[a],(range_count[a]+1)*sizeof(picture));
		else
			paper[a]=(picture *)malloc(sizeof(picture));

		paper[a][range_count[a]].end=b;
		paper[a][range_count[a]].color=x;
		paper[a][range_count[a]++].priority=i;
	}

	pq=(picture *)malloc((Q+1)*sizeof(picture));

	for(int i=1;i<=N;++i)
	{
		for(int j=0;j<range_count[i];++j)
			push(paper[i][j]);

		if(range_count[i])
			free(paper[i]);

		while(1<size&&pq[1].end<i)
			pop();

		printf("%d ", size==1?0:pq[1].color);
	}
	free(paper);
	free(range_count);
	free(pq);
	return 0;
}
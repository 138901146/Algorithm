#include<stdio.h>
#include<malloc.h>

typedef struct
{
	int r, c, value;
}
corn;

int size=1;
corn *pq=NULL;

void push(corn data)
{
	int index=size;

	pq[size++]=data;

	while(1<index)
	{
		int next=index>>1;

		if(pq[index].value<pq[next].value)
			break;

		pq[0]=pq[index];
		pq[index]=pq[next];
		pq[next]=pq[0];
		index=next;
	}
}

corn pop(void)
{
	int index=1;

	pq[0]=pq[1];
	pq[1]=pq[--size];

	while(index<size)
	{
		int left=index<<1, right=left|1, next=right<size?pq[left].value<pq[right].value?right:left:left<size?left:index;

		if(pq[next].value<=pq[index].value)
			break;

		corn temp=pq[index];
		pq[index]=pq[next];
		pq[next]=temp;
		index=next;
	}

	return pq[0];
}

int main(void)
{
	int N, M, dr[4]={-1,0,0,1}, dc[4]={0,-1,1,0}, K;
	corn **a=NULL;

	scanf("%d%d", &N, &M);

	a=(corn **)malloc(N*sizeof(corn *));
	for(int r=0;r<N;++r)
	{
		a[r]=(corn *)malloc(M*sizeof(corn));

		for(int c=0;c<M;++c)
		{
			a[r][c].r=r;
			a[r][c].c=c;
			scanf("%d", &a[r][c].value);
		}
	}

	scanf("%d", &K);

	pq=(corn *)malloc((N*M+1)*sizeof(corn));

	for(int r=0;r<N;++r)
	{
		if(a[r][0].value)
		{
			push(a[r][0]);
			a[r][0].value=0;
		}
		if(a[r][M-1].value)
		{
			push(a[r][M-1]);
			a[r][M-1].value=0;
		}
	}
	for(int c=0;c<M;++c)
	{
		if(a[0][c].value)
		{
			push(a[0][c]);
			a[0][c].value=0;
		}
		if(a[N-1][c].value)
		{
			push(a[N-1][c]);
			a[N-1][c].value=0;
		}
	}

	while(K--)
	{
		corn c=pop();

		printf("%d %d\n", c.r+1, c.c+1);

		for(int i=0;i<4;++i)
		{
			int next_r=c.r+dr[i], next_c=c.c+dc[i];

			if(next_r<0||N<=next_r||next_c<0||M<=next_c||!a[next_r][next_c].value)
				continue;

			push(a[next_r][next_c]);
			a[next_r][next_c].value=0;
		}
	}

	for(int r=0;r<N;++r)
		free(a[r]);
	free(a);
	free(pq);
	return 0;
}
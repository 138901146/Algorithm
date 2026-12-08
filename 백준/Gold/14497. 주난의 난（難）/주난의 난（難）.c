#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

#define INF 131072

typedef struct
{
	int r, c, jump;
}
location;

location *pq=NULL;
int size=1, capacity;

location pop(void)
{
	int index=1;

	pq[0]=pq[1];
	pq[1]=pq[--size];

	while(index<size)
	{
		int left=index<<1, right=left|1, next=right<size?pq[left].jump<pq[right].jump?left:right:left<size?left:index;

		if(pq[index].jump<=pq[next].jump)
			break;

		location temp=pq[index];
		pq[index]=pq[next];
		pq[next]=temp;
		index=next;
	}

	return pq[0];
}

void push(location node)
{
	int index=size;

	if(size+1==capacity)
	{
		capacity<<=1;
		pq=realloc(pq,capacity*sizeof(location));
	}

	pq[size++]=node;

	while(1<index)
	{
		int next=index>>1;

		if(pq[next].jump<=pq[index].jump)
			break;

		pq[0]=pq[index];
		pq[index]=pq[next];
		pq[next]=pq[0];
		index=next;
	}
}

int main(void)
{
	int N, M, x1, y1, x2, y2, dr[4]={-1,0,0,1}, dc[4]={0,-1,1,0};
	char **class=NULL;
	location **min=NULL;

	scanf("%d%d", &N, &M);
	scanf("%d%d%d%d", &x1, &y1, &x2, &y2);

	--x1;
	--y1;
	--x2;
	--y2;

	class=(char **)malloc(N*sizeof(char *));
	for(int r=0;r<N;++r)
	{
		class[r]=(char *)calloc(M+1,sizeof(char));
		scanf("%s", class[r]);
	}

	min=(location **)malloc(N*sizeof(location *));
	for(int r=0;r<N;++r)
	{
		min[r]=(location *)malloc(M*sizeof(location));
		for(int c=0;c<M;++c)
		{
			min[r][c].r=r;
			min[r][c].c=c;
			min[r][c].jump=INF;
		}
	}
	min[x1][y1].jump=1;

	capacity=N*M+1;
	pq=(location *)malloc(capacity*sizeof(location));

	push(min[x1][y1]);
	while(1<size)
	{
		location current=pop();

		if(min[current.r][current.c].jump!=current.jump)
			continue;

		for(int i=0;i<4;++i)
		{
			int next_r=current.r+dr[i], next_c=current.c+dc[i];

			if(next_r<0||N<=next_r||next_c<0||M<=next_c)
				continue;
			else if(class[next_r][next_c]=='0'&&current.jump<min[next_r][next_c].jump)
			{
				min[next_r][next_c].jump=current.jump;
				push(min[next_r][next_c]);
			}
			else if(class[next_r][next_c]=='1'&&current.jump+1<min[next_r][next_c].jump)
			{
				min[next_r][next_c].jump=current.jump+1;
				push(min[next_r][next_c]);
			}
			else if(next_r==x2&&next_c==y2)
				min[x2][y2].jump=current.jump<min[x2][y2].jump?current.jump:min[x2][y2].jump;
		}
	}

	printf("%d", min[x2][y2].jump);

	for(int r=0;r<N;++r)
	{
		free(class[r]);
		free(min[r]);
	}
	free(class);
	free(min);
	free(pq);
	return 0;
}
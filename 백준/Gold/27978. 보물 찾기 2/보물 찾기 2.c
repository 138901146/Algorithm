#include<stdio.h>
#include<malloc.h>

#define INF 123456789

typedef struct
{
	int r, c, fuel;
}
location;

int size=1, capacity;
location *pq=NULL;

void push(location node)
{
	int index=size;

	if(size==capacity)
	{
		capacity<<=1;
		pq=realloc(pq,capacity*sizeof(location));
	}

	pq[size++]=node;

	while(1<index)
	{
		int next=index>>1;

		if(pq[next].fuel<=pq[index].fuel)
			break;

		pq[0]=pq[index];
		pq[index]=pq[next];
		pq[next]=pq[0];
		index=next;
	}
}

location pop(void)
{
	int index=1;

	pq[0]=pq[1];
	pq[1]=pq[--size];

	while(index<size)
	{
		int left=index<<1, right=left|1, next=right<size?pq[left].fuel<pq[right].fuel?left:right:left<size?left:index;

		if(pq[index].fuel<=pq[next].fuel)
			break;

		location temp=pq[index];
		pq[index]=pq[next];
		pq[next]=temp;
		index=next;
	}

	return pq[0];
}

int main(void)
{
	int W, H, dr[8]={-1,0,1,1,1,0,-1,-1}, dc[8]={1,1,1,0,-1,-1,-1,0}, treasure, ship;
	char **map=NULL;
	location **min=NULL;

	scanf("%d%d", &H, &W);

	map=(char **)malloc(H*sizeof(char *));
	for(int r=0;r<H;++r)
	{
		map[r]=(char *)calloc(W+1,sizeof(char));
		scanf("%s", map[r]);
	}

	min=(location **)malloc(H*sizeof(location *));
	for(int r=0;r<H;++r)
	{
		min[r]=(location *)malloc(W*sizeof(location));
		for(int c=0;c<W;++c)
		{
			min[r][c].r=r;
			min[r][c].c=c;
			min[r][c].fuel=INF;

			if(map[r][c]=='*')
				treasure=r<<9|c;
			else if(map[r][c]=='K')
			{
				ship=r<<9|c;
				min[r][c].fuel=0;
			}
		}
	}

	pq=(location *)malloc(W*H*sizeof(location));
	push(min[ship>>9][ship&511]);

	while(1<size)
	{
		location current=pop();

		if(min[current.r][current.c].fuel!=current.fuel)
			continue;

		for(int i=0;i<3;++i)
		{
			int next_r=current.r+dr[i], next_c=current.c+dc[i];

			if(next_r<0||H<=next_r||W<=next_c||map[next_r][next_c]=='#'||min[next_r][next_c].fuel<=current.fuel)
				continue;

			min[next_r][next_c].fuel=current.fuel;
			push(min[next_r][next_c]);
		}
		for(int i=3;i<8;++i)
		{
			int next_r=current.r+dr[i], next_c=current.c+dc[i];

			if(next_r<0||H<=next_r||next_c<0||W<=next_c||map[next_r][next_c]=='#'||min[next_r][next_c].fuel<=current.fuel+1)
				continue;

			min[next_r][next_c].fuel=current.fuel+1;
			push(min[next_r][next_c]);
		}
	}

	printf("%d", min[treasure>>9][treasure&511].fuel==INF?-1:min[treasure>>9][treasure&511].fuel);

	for(int r=0;r<H;++r)
	{
		free(map[r]);
		free(min[r]);
	}
	free(map);
	free(min);
	free(pq);
	return 0;
}
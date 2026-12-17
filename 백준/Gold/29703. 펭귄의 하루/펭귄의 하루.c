#include<stdio.h>
#include<malloc.h>

#define INF 123456789

int main(void)
{
	int N, M, **start=NULL, **home=NULL, S, H, dr[4]={-1,0,0,1}, dc[4]={0,-1,1,0}, *queue=NULL, front=0, rear=1, min=INF;
	char **village=NULL;

	scanf("%d%d", &N, &M);

	village=(char **)malloc(N*sizeof(char *));
	start=(int **)malloc(N*sizeof(int *));
	home=(int **)malloc(N*sizeof(int *));

	for(int r=0;r<N;++r)
	{
		village[r]=(char *)calloc(M+1,sizeof(char));
		scanf("%s", village[r]);
	}

	for(int r=0;r<N;++r)
	{
		start[r]=(int *)malloc(M*sizeof(int));
		home[r]=(int *)malloc(M*sizeof(int));

		for(int c=0;c<M;++c)
		{
			start[r][c]=home[r][c]=INF;

			if(village[r][c]=='S')
			{
				S=r<<10|c;
				start[r][c]=0;
			}
			else if(village[r][c]=='H')
			{
				H=r<<10|c;
				home[r][c]=0;
			}
		}
	}

	queue=(int *)malloc(N*M*sizeof(int));

	queue[0]=S;
	while(front<rear)
	{
		int r=queue[front]>>10, c=queue[front]&1023;

		for(int i=0;i<4;++i)
		{
			int next_r=r+dr[i], next_c=c+dc[i];

			if(next_r<0||N<=next_r||next_c<0||M<=next_c||village[next_r][next_c]=='D'||start[next_r][next_c]<=start[r][c]+1)
				continue;

			start[next_r][next_c]=start[r][c]+1;
			queue[rear++]=next_r<<10|next_c;
		}

		++front;
	}

	queue[0]=H;
	front=0;
	rear=1;
	while(front<rear)
	{
		int r=queue[front]>>10, c=queue[front]&1023;

		for(int i=0;i<4;++i)
		{
			int next_r=r+dr[i], next_c=c+dc[i];

			if(next_r<0||N<=next_r||next_c<0||M<=next_c||village[next_r][next_c]=='D'||home[next_r][next_c]<=home[r][c]+1)
				continue;

			home[next_r][next_c]=home[r][c]+1;
			queue[rear++]=next_r<<10|next_c;
		}

		++front;
	}

	for(int r=0;r<N;++r)
	{
		for(int c=0;c<M;++c)
			if(village[r][c]=='F'&&start[r][c]+home[r][c]<min)
				min=start[r][c]+home[r][c];
		free(village[r]);
		free(start[r]);
		free(home[r]);
	}
	free(village);
	free(start);
	free(home);
	free(queue);

	printf("%d", min==INF?-1:min);
	return 0;
}
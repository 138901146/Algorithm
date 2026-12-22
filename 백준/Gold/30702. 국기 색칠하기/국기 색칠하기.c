#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

int main(void)
{
	int N, M, *queue=NULL, front, rear, dr[4]={-1,0,0,1}, dc[4]={0,-1,1,0};
	char **A=NULL, **B=NULL;
	bool **colored=NULL, convertable=true;

	scanf("%d%d", &N, &M);

	A=(char **)malloc(N*sizeof(char *));
	B=(char **)malloc(N*sizeof(char *));
	colored=(bool **)malloc(N*sizeof(bool *));

	for(int r=0;r<N;++r)
	{
		A[r]=(char *)calloc(M+1,sizeof(char));
		B[r]=(char *)calloc(M+1,sizeof(char));
		colored[r]=(bool *)calloc(M,sizeof(bool));

		scanf("%s", A[r]);
	}
	for(int r=0;r<N;++r)
		scanf("%s", B[r]);

	queue=(int *)malloc(N*M*sizeof(int));
	for(int r=0;r<N&&convertable;++r)
		for(int c=0;c<M&&convertable;++c)
			if(A[r][c]!=B[r][c]&&A[r][c]!=B[r][c]+32)
			{
				if(colored[r][c])
				{
					convertable=false;
					break;
				}

				front=rear=0;
				colored[r][c]=true;
				queue[rear++]=r<<6|c;

				while(front<rear)
				{
					int current_r=queue[front]>>6, current_c=queue[front]&63;

					for(int i=0;i<4;++i)
					{
						int next_r=current_r+dr[i], next_c=current_c+dc[i];

						if(next_r<0||N<=next_r||next_c<0||M<=next_c||A[next_r][next_c]!=A[r][c]||colored[next_r][next_c])
							continue;

						colored[next_r][next_c]=true;
						queue[rear++]=next_r<<6|next_c;
					}

					++front;
				}

				for(int i=0;i<rear;++i)
					A[queue[i]>>6][queue[i]&63]=B[r][c]+32;
			}

	for(int r=0;r<N&&convertable;++r)
		for(int c=0;c<M;++c)
			if(A[r][c]!=B[r][c]&&A[r][c]!=B[r][c]+32)
			{
				convertable=false;
				break;
			}

	printf("%s", convertable?"YES":"NO");
	while(N--)
	{
		free(A[N]);
		free(B[N]);
		free(colored[N]);
	}
	free(A);
	free(B);
	free(colored);
	free(queue);
	return 0;
}
#include<stdio.h>

#define MAX(x,y) (x)<(y)?(y):(x)

int main(void)
{
	int N, v[2001], profit[2001][2]={0}, current=0, next=1, max=0;

	scanf("%d", &N);

	for(int i=0;i<N;++i)
		scanf("%d", &v[i]);

	profit[1][0]=v[0];
	if(1<N)
		profit[0][0]=v[N-1];

	for(int i=2;i<=N;++i,current^=1,next^=1)
	{
		for(int j=0;j<=N;++j)
			profit[j][next]=profit[j][current];

		profit[0][next]=profit[0][current]+i*v[N-i];
		for(int j=1;j<=i;++j)
			profit[j][next]=MAX(profit[j-1][current]+i*v[j-1],profit[j][current]+i*v[N-i+j]);
	}

	for(int i=0;i<=N;++i)
		max=MAX(max,profit[i][current]);

	printf("%d", max);
	return 0;
}
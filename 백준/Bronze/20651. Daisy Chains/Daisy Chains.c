#include<stdio.h>

int main(void)
{
	int N, p[1001]={0}, ans=0;

	scanf("%d", &N);

	for(int i=1;i<=N;++i)
		scanf("%d", &p[i]);

	for(int i=1;i<=N;++i)
	{
		p[i]+=p[i-1];

		for(int j=1;j<=i;++j)
		{
			int count=0;

			for(int k=j;k<=i&&!count;++k)
				if((p[k]-p[k-1])*(i-j+1)==p[i]-p[j-1])
					count=1;

			ans+=count;
		}
	}

	printf("%d", ans);
	return 0;
}
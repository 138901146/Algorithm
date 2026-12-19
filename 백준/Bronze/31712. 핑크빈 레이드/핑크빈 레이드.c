#include<stdio.h>

int main(void)
{
	int C[3], D[3], H, t=-1;

	for(int i=0;i<3;++i)
		scanf("%d%d", &C[i], &D[i]);
	scanf("%d", &H);

	while(0<H)
	{
		++t;
		for(int i=0;i<3;++i)
			if(t%C[i]==0)
				H-=D[i];
	}

	printf("%d", t);
	return 0;
}
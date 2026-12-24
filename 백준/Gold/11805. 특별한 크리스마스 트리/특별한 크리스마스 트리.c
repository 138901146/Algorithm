#include<stdio.h>

int main(void)
{
	int T;

	scanf("%d", &T);

	for(int t=1;t<=T;++t)
	{
		long long H, L, step=0, count=0;

		scanf("%lld%lld", &H, &L);

		while(1<<step<=L)
			count+=1<<step++;
		count+=(H-step+1)*L;

		printf("Case %d: %lld\n", t, count);
	}

	return 0;
}
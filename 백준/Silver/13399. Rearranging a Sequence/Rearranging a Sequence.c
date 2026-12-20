#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

int main(void)
{
	int n, m, e, *stack=NULL, top=0;
	bool *proceed=NULL;

	scanf("%d%d", &n, &m);

	stack=(int *)malloc(m*sizeof(int));

	while(m--)
		scanf("%d", &stack[top++]);

	proceed=(bool *)calloc(n+1,sizeof(bool));

	while(top)
		if(!proceed[stack[--top]])
		{
			printf("%d\n", stack[top]);
			proceed[stack[top]]=true;
		}

	for(int i=1;i<=n;++i)
		if(!proceed[i])
			printf("%d\n", i);

	free(stack);
	free(proceed);
	return 0;
}
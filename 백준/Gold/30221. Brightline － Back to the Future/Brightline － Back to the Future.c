#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

#define INF 1050000000

typedef struct
{
	int s, e, a;
}
train;

int main(void)
{
	int n, m, *age=NULL;
	char t;
	train *path=NULL;

	scanf("%d%d", &n, &m);

	path=(train *)malloc(m*sizeof(train));
	age=(int *)malloc((n+1)*sizeof(int));

	for(int i=0;i<m;++i)
	{
		scanf("%d%d %c%d", &path[i].s, &path[i].e, &t, &path[i].a);
		if(t=='r')
			path[i].a=-path[i].a;
	}

	age[1]=0;
	for(int i=2;i<=n;++i)
		age[i]=INF;

	for(int v=1;v<n;++v)
		for(int e=0;e<m;++e)
			if(age[path[e].s]!=INF&&age[path[e].s]+path[e].a<age[path[e].e])
				age[path[e].e]=age[path[e].s]+path[e].a;

	for(int i=2;i<=n;++i)
		if(age[i]<0)
			printf("%d\n", i);

	free(age);
	free(path);
	return 0;
}
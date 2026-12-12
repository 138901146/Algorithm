#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

int *parent=NULL;

int find_parent(int x)

{
	if(parent[x]==x)
		return x;

	return parent[x]=find_parent(parent[x]);
}

bool union_parent(int x,int y)
{
	int parent_x=find_parent(x), parent_y=find_parent(y);

	if(parent_x==parent_y)
		return false;

	parent[parent_x]=parent_y;

	return true;
}

int main(void)
{
	int N, M, count=0;
	char **map=NULL;

	scanf("%d%d", &N, &M);

	map=(char **)malloc(N*sizeof(char *));
	parent=(int *)malloc((N+1<<10)*sizeof(int));

	for(int r=0;r<N;++r)
	{
		map[r]=(char *)calloc(M+1,sizeof(char));
		scanf("%s", map[r]);

		for(int c=0;c<M;++c)
			parent[r<<10|c]=(r<<10|c);
	}

	for(int i=0;i<N;++i)
		for(int j=0;j<M;++j)
		{
			if(parent[i<<10|j]!=(i<<10|j))
				continue;

			int r=i, c=j;

			do
			{
				switch(map[r][c])
				{
					case 'N':
						--r;
						break;
					case 'W':
						--c;
						break;
					case 'E':
						++c;
						break;
					case 'S':
						++r;
						break;
				}
			}
			while(union_parent(i<<10|j,r<<10|c));
		}

	for(int r=0;r<N;++r)
	{
		for(int c=0;c<M;++c)
			count+=parent[r<<10|c]==(r<<10|c);
		free(map[r]);
	}
	free(map);
	free(parent);

	printf("%d", count);
	return 0;
}
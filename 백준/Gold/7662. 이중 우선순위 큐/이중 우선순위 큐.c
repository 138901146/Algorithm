#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

typedef struct
{
	int min, max;
}
result;

int *node=NULL;

int pop_max(int *queue,int *size)
{
	int index=1;

	queue[0]=queue[1];
	queue[1]=queue[--(*size)];

	while(index<*size)
	{
		int left=index<<1, right=left|1, next=right<*size?node[queue[left]]<node[queue[right]]?right:left:left<*size?left:index;

		if(node[queue[next]]<=node[queue[index]])
			break;

		int temp=queue[index];
		queue[index]=queue[next];
		queue[next]=temp;
		index=next;
	}

	return queue[0];
}

int pop_min(int *queue,int *size)
{
	int index=1;

	queue[0]=queue[1];
	queue[1]=queue[--(*size)];

	while(index<*size)
	{
		int left=index<<1, right=left|1, next=right<*size?node[queue[left]]<node[queue[right]]?left:right:left<*size?left:index;

		if(node[queue[index]]<=node[queue[next]])
			break;

		int temp=queue[index];
		queue[index]=queue[next];
		queue[next]=temp;
		index=next;
	}

	return queue[0];
}

void push_max(int *queue,int *size,int data)
{
	int index=*size;

	queue[(*size)++]=data;

	while(1<index)
	{
		int next=index>>1;

		if(node[queue[index]]<=node[queue[next]])
			break;

		queue[0]=queue[index];
		queue[index]=queue[next];
		queue[next]=queue[0];
		index=next;
	}
}

void push_min(int *queue,int *size,int data)
{
	int index=*size;

	queue[(*size)++]=data;

	while(1<index)
	{
		int next=index>>1;

		if(node[queue[next]]<=node[queue[index]])
			break;

		queue[0]=queue[index];
		queue[index]=queue[next];
		queue[next]=queue[0];
		index=next;
	}
}

int main(void)
{
	int T, *max=NULL, *min=NULL, size_max, size_min, count;
	result *answer=NULL;

	scanf("%d", &T);

	answer=(result *)malloc(T*sizeof(result));
	max=(int *)malloc(1000001*sizeof(int));
	min=(int *)malloc(1000001*sizeof(int));
	node=(int *)malloc(1000001*sizeof(int));

	for(int t=0;t<T;++t)
	{
		int k, n;
		bool *deleted=NULL;
		char command;

		scanf("%d", &k);

		deleted=(bool *)calloc(k,sizeof(bool));
		count=0;
		size_max=size_min=1;

		for(int i=0;i<k;++i)
		{
			getchar();
			scanf("%c%d", &command, &n);

			if(command=='D')
			{
				if(count)
				{
					if(n==1)
					{
						do
						{
							pop_max(max,&size_max);
						}
						while(deleted[max[0]]);
						deleted[max[0]]=true;
					}
					else
					{
						do
						{
							pop_min(min,&size_min);
						}
						while(deleted[min[0]]);
						deleted[min[0]]=true;
					}

					--count;
				}
				else
					size_max=size_min=1;
			}
			else
			{
				++count;
				node[i]=n;
				push_max(max,&size_max,i);
				push_min(min,&size_min,i);
			}

			if(!count)
				size_max=size_min=1;
		}

		if(count)
		{
			while(deleted[min[1]])
				pop_min(min,&size_min);
			while(deleted[max[1]])
				pop_max(max,&size_max);
			answer[t].max=node[max[1]];
			answer[t].min=node[min[1]];
		}
		else
		{
			answer[t].max=0;
			answer[t].min=1;
		}

		free(deleted);
	}

	for(int t=0;t<T;++t)
		if(answer[t].max<answer[t].min)
			printf("EMPTY\n");
		else
			printf("%d %d\n", answer[t].max, answer[t].min);

	free(max);
	free(min);
	free(node);
	free(answer);
	return 0;
}
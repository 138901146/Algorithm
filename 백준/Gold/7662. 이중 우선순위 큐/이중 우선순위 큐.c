#include<stdio.h>
#include<stdbool.h>
#include<malloc.h>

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
	int T;

	scanf("%d", &T);

	while(T--)
	{
		int k, n, *max, size_max, *min, size_min, count=0;
		bool *deleted=NULL;
		char command;

		scanf("%d", &k);

		max=(int *)malloc(k*4*sizeof(int));
		min=(int *)malloc(k*4*sizeof(int));
		node=(int *)malloc(k*sizeof(int));
		deleted=(bool *)calloc(k,sizeof(bool));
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
			printf("%d %d\n", node[max[1]], node[min[1]]);
		}
		else
			printf("EMPTY\n");

		free(max);
		free(min);
		free(node);
		free(deleted);
	}

	return 0;
}
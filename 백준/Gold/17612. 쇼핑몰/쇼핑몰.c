#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

typedef struct
{
	int id, end;
}
counter;

typedef struct
{
	int customer_id, counter_id, end;
}
customer;

int size=1, capacity;
counter *pq=NULL;

int compare(const void *x,const void *y)
{
	return ((customer *)x)->end<((customer *)y)->end?-1:((customer *)y)->end<((customer *)x)->end?1:((customer *)x)->counter_id<((customer *)y)->counter_id?1:-1;
}

bool is_prior(counter x,counter y)
{
	return x.end<y.end||x.end==y.end&&x.id<=y.id;
}

void push(counter data)
{
	int index=size;

	if(size+1==capacity)
	{
		capacity<<=1;
		pq=(counter *)realloc(pq,capacity*sizeof(counter));
	}

	pq[size++]=data;

	while(1<index)
	{
		int next=index>>1;

		if(is_prior(pq[next],pq[index]))
			break;

		pq[0]=pq[index];
		pq[index]=pq[next];
		pq[next]=pq[0];
		index=next;
	}
}

counter pop(void)
{
	int index=1;

	pq[0]=pq[1];
	pq[1]=pq[--size];

	while(index<size)
	{
		int left=index<<1, right=left|1, next=right<size?is_prior(pq[left],pq[right])?left:right:left<size?left:index;

		if(is_prior(pq[index],pq[next]))
			break;

		counter temp=pq[index];
		pq[index]=pq[next];
		pq[next]=temp;
		index=next;
	}

	return pq[0];
}

int main(void)
{
	int N, k, id, w;
	long long r=0;
	customer *out=NULL;

	scanf("%d%d", &N, &k);

	capacity=k+1;
	pq=(counter *)malloc(capacity*sizeof(counter));
	for(int i=0;i<k;++i)
	{
		counter node={i,0};
		push(node);
	}

	out=(customer *)malloc(N*sizeof(customer));
	for(int i=0;i<N;++i)
	{
		counter allocated=pop();

		scanf("%d%d", &id, &w);

		allocated.end+=w;

		out[i].customer_id=id;
		out[i].counter_id=allocated.id;
		out[i].end=allocated.end;

		push(allocated);
	}

	qsort((void *)out,(size_t)N,sizeof(customer),compare);
	for(int i=0;i<N;++i)
		r+=(long long)out[i].customer_id*(i+1);

	printf("%lld", r);
	free(pq);
	free(out);
	return 0;
}
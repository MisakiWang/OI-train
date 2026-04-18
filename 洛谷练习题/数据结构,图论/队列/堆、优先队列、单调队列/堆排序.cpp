#include<bits/stdc++.h>
using namespace std;
int heap_size,n;
int heap[100001];
void put(int d)//建堆 
{
	int now,next;
	heap[++heap_size]=d;
	now=heap_size;
	while(now>1)
	{
		next=now>>1;
		if(heap[now]>=heap[next])
			return;
		swap(heap[now],heap[next]);
		now=next;
	}
}
int get()//出堆并且维护堆 
{
	int now,next,res;
	res=heap[1];
	heap[1]=heap[heap_size--];
	now=1;
	while(now*2<=heap_size)
	{
		next=now*2;
		if(next<heap_size&&heap[next+1]<heap[next])
			next++;
		if(heap[now]<=heap[next])
			return res;
		swap(heap[now],heap[next]);
		now=next;
	}
	return res;
}
void work()
{
	int i,x,y,ans=0;
	cin>>n;//输入n个数 
	for(i=1;i<=n;i++)
	{
		cin>>x;//输入数并建堆 
		put(x);
	}
	for(i=1;i<n;i++)
		cout<<get()<<" ";
	cout<<get()<<endl;
}
int main()
{
	work();
	return 0;
}

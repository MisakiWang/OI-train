#include<bits/stdc++.h>
using namespace std;
int heap_size,n;
int heap[30001];
void swap(int &a,int &b)//加&后变量可修改 
{
	int t=a;a=b;b=t;
}
void put(int d)//向堆中压入元素d 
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
int get()//取出堆顶元素 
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
	int x,y,ans=0;
	cin>>n;
	for(int i=1;i<=n;i++)//建堆，其实直接将数组排序也是建堆方法之一 
	{
		cin>>x;
		put(x);
	}
	for(int i=1;i<n;i++)//取，求和，插入 
	{
		x=get();
		y=get();//也可省去这一步，而直接将x累加到heap[1]然后调整 
		ans+=x+y;
		put(x+y);
	} 
	cout<<ans<<endl;
}
int main()
{
	ios::sync_with_stdio(false);//优化。打消iostream的输入输出缓存，使得cin cout时间和printf scanf 相差无几 
	work();
	return 0;
}

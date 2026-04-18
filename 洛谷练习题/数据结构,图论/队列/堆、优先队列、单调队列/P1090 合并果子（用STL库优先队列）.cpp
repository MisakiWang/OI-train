#include<bits/stdc++.h>
using namespace std;
int n;
priority_queue<int,vector<int>,greater<int> > h;//定义一个优先队列 
void work()
{
	int x,y,ans=0;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>x;
		h.push(x);//加入队列 
	}
	for(int i=1;i<n;i++)
	{
		x=h.top();//把队顶元素赋值给x 
		h.pop();//取出队顶元素 
		y=h.top();//同上 
		h.pop();
		ans+=x+y;
		h.push(x+y);//再把和加入对列 
	}
	cout<<ans<<endl;
}
int main()
{
	work();
	return 0;
}

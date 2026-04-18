#include<bits/stdc++.h>
using namespace std;
int f[200001],d[200001],n,minn;
int find(int x)
{
	if(x!=f[x])
	{
		int a=f[x];
		f[x]=find(f[x]);
		d[x]+=d[a];
	}
	return f[x];
}
void add(int x,int y)
{
	int xx=find(x),yy=find(y);
	if(xx!=yy)
		f[xx]=yy,d[x]=d[y]+1;
	else
		minn=min(minn,d[x]+d[y]+1);
}
int main()
{
	minn=0x7fffffff;
	cin>>n;
	for(int i=1;i<=n;i++)
		f[i]=i;
	for(int i=1,a;i<=n;i++)
	{
		cin>>a;
		add(i,a);
	}
	cout<<minn;
	return 0;
}

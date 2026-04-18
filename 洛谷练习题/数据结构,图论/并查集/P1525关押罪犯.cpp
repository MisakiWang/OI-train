#include<bits/stdc++.h>
using namespace std;
int f[20001],t[20001];
struct bian
{
	int u,v,w;
}b[100001];
bool cmp(bian x,bian y){
	return x.w>y.w;
}
int find(int x)
{
	if(f[x]!=x)
		return find(f[x]);
	return f[x];
}
int main()
{
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		f[i]=i;
	for(int i=1;i<=m;i++)
		cin>>b[i].u>>b[i].v>>b[i].w;
	sort(b+1,b+1+m,cmp);
	for(int i=1;i<=m;i++)
	{
		int xx=find(b[i].u),yy=find(b[i].v),x=b[i].u,y=b[i].v;
		if(xx==yy)
		{
			cout<<b[i].w;
			return 0;
		}	
		if(!t[x])
			t[x]=y;
		else
			f[yy]=find(t[x]);
		if(!t[y])
			t[y]=x;
		else
			f[xx]=find(t[y]);
	}
	cout<<0;
	return 0;
}

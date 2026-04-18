#include<bits/stdc++.h>
using namespace std;
int f[301],num,tot,k;
struct edge
{
	int u,v,dis;
}e[100001];
bool cmp(edge x,edge y)
{
	return x.dis<y.dis;
}
int find(int x)
{
	if(f[x]!=x)
		f[x]=find(f[x]);
	return f[x];
}
int main()
{
	int n,m;
	cin>>n>>m;
	cout<<n-1<<" ";
	for(int i=1;i<=n;i++)
		f[i]=i;
	for(int i=1;i<=m;i++)
		cin>>e[i].u>>e[i].v>>e[i].dis;
	sort(e+1,e+1+m,cmp);
	for(int i=1;i<=m;i++)
	{
		int la=find(e[i].u);
		int lb=find(e[i].v);
		if(la!=lb)
		{
			f[lb]=la;
			tot++;
			k=e[i].dis;
		}
		if(tot==n-1)
			break;
	}
	cout<<k;
	return 0;
}

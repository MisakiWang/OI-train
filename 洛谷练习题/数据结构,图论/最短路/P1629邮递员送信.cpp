#include<bits/stdc++.h>
using namespace std;
const int inf=1e9;
bool vis[10001];
int f[10005][10005],sum,t[10005];
int n,m,u,v,w;
inline int read ()
{
    int X = 0,w = 0; char ch = 0;
    while(!isdigit(ch)) {w |= ch == '-', ch = getchar();}
    while(isdigit(ch)) X = (X << 3) + (X << 1) + (ch ^ 48), ch = getchar();
    return w?-X:X;
}
void dijkstra()
{
	vis[1]=1;
	for(int i=1;i<n;i++)
	{
		int minn=inf,v;
		for(int j=1;j<=n;j++)
			if(!vis[j]&&minn>t[j])
				minn=t[j],v=j;
		vis[v]=1;
		for(int j=1;j<=n;j++)
			if(!vis[j])
				t[j]=min(t[j],t[v]+f[v][j]);
	}
}
int main()
{
	
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		t[i]=inf;
	for(register int i=1;i<=n;i++)
		for(register int j=1;j<=m;j++)
			if(i!=j)
				f[i][j]=inf;
	for(register int i=1;i<=m;i++)
	{
		u=read(),v=read(),w=read();
		f[u][v]=min(f[u][v],w);	
	}
	for(int i=1;i<=n;i++)
		if(f[1][i]!=inf)
			t[i]=f[1][i];
	dijkstra();
	for(int i=1;i<=n;i++)
		sum+=t[i];
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			swap(f[i][j],f[j][i]);
	for(int i=1;i<=n;i++)
		t[i]=inf;
	memset(vis,0,sizeof(vis));
	for(int i=1;i<=n;i++)
		if(f[1][i]!=inf)
			t[i]=f[1][i];
	dijkstra();
	for(int i=1;i<=n;i++)
		sum+=t[i];
	cout<<sum;
	return 0;
}

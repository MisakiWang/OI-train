#include<bits/stdc++.h>
using namespace std;
int mp[101][101],dis[101][101],ans;
int main()
{
	int n,m,u,v,w;
	ans=1000000;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			if(i!=j)
				mp[i][j]=dis[i][j]=1000000;
	for(int i=1;i<=m;i++)
	{
		cin>>u>>v>>w;
		dis[u][v]=dis[v][u]=mp[u][v]=mp[v][u]=min(mp[u][v],w);
	}
	for(int k=1;k<=n;k++)
	{
		for(int i=1;i<k;i++)
			for(int j=i+1;j<k;j++)
				ans=min(ans,dis[i][j]+mp[i][k]+mp[k][j]);
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)	
					dis[j][i]=dis[i][j]=min(dis[i][j],dis[i][k]+dis[k][j]);
	}
	if(ans==1000000)
		cout<<"No solution.";
	else
		cout<<ans;
	return 0;		
}

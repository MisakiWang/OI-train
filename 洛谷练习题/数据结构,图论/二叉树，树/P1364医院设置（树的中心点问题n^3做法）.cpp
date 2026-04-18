#include<bits/stdc++.h>
using namespace std;
int a[101];
int g[101][101];
int minx;
int main()
{
	minx=10000000;
	int n,l,r;
	cin>>n;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			g[i][j]=1000000;
	for(int i=1;i<=n;i++)
		g[i][i]=0;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i]>>l>>r;
		if(l>0)
			g[i][l]=g[l][i]=1;
		if(r>0)
			g[i][r]=g[r][i]=1;
	}
	for(int k=1;k<=n;k++)
		for(int i=1;i<=n;i++)	
		if(i!=k)
			for(int j=1;j<=n;j++)
			if(i!=j&&j!=k&&g[i][k]+g[k][j]<g[i][j])
				g[i][j]=g[i][k]+g[k][j];
	for(int i=1;i<=n;i++)
	{
		int sum=0;
		for(int j=1;j<=n;j++)
			sum+=g[i][j]*a[j];
		minx=min(minx,sum);
	}
	cout<<minx;
	return 0;
}

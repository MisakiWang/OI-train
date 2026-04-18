#include<bits/stdc++.h>
using namespace std;
int sum[51][51][51][51];
int a[51][51];
int main()
{
	int n,x,y,z;
	cin>>n>>x>>y>>z;
	while(x&&y&&z)
	{
		a[x][y]=z;
		cin>>x>>y>>z;
	}
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			for(int k=1;k<=n;k++)
				for(int l=1;l<=n;l++)
				{
					int b=max(sum[i-1][j][k-1][l],sum[i][j-1][k][l-1]);
					int c=max(sum[i-1][j][k][l-1],sum[i][j-1][k-1][l]);
					sum[i][j][k][l]=max(b,c)+a[i][j];
					if(i!=k&&j!=l)
						sum[i][j][k][l]+=a[k][l];
				}
	cout<<sum[n][n][n][n];
	return 0;
}

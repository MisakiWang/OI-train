#include<bits/stdc++.h>
using namespace std;
int n,m,k,ans,t;
int d[1001][1001],a[1001][1001];
bool check(int x)
{
	return x<k;
}
int main()
{
	int l=1000000,r=0;
	cin>>n>>m>>k;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
		{
			cin>>a[i][j];
			l=min(l,a[i][j]);
			r=max(r,a[i][j]);
		}	
	while(l<=r)
	{
		memset(d,0,sizeof(d));
		int mid=(l+r)/2,maxb=0;
		for(int i=1;i<=n;i++)
			for(int j=1;j<=m;j++)
			{
					if(a[i][j]<mid)
					d[i][j]=0;
				else
					d[i][j]=min(min(d[i-1][j],d[i][j-1]),d[i-1][j-1])+1;
				maxb=max(maxb,d[i][j]);
			}
		if(check(maxb))
			r=mid-1;
		else
		{
			l=mid+1;
			ans=maxb;
		}
	}
	cout<<r<<" "<<ans;
	return 0;
}

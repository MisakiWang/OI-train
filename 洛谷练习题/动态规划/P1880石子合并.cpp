#include<bits/stdc++.h>
using namespace std;
long long f1[202][202],s[202],ans1=100000000,ans2;
long long f2[202][202];
int main()
{
	int n,x;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>x;
		s[i]=s[i-1]+x;
	}
	for(int i=1;i<=n;i++)
		s[i+n]+=s[i+n-1]+s[i]-s[i-1];
	memset(f1,127/3,sizeof(f1));
	for(int i=1;i<=n+n;i++)
	{
		f1[i][i]=0;
		f2[i][i]=0;
	}	
	for(int i=n+n-1;i>=1;i--)
		for(int j=i+1;j<=n+n&&j-i<n;j++)
			for(int k=i;k<j;k++)
			{
				f1[i][j]=min(f1[i][j],f1[i][k]+f1[k+1][j]+s[j]-s[i-1]);
				f2[i][j]=max(f2[i][j],f2[i][k]+f2[k+1][j]+s[j]-s[i-1]);
			}
	for(int i=1;i<=n;i++)
	{
		ans1=min(ans1,f1[i][i+n-1]);	
		ans2=max(ans2,f2[i][i+n-1]);
	}
	cout<<ans1<<endl<<ans2;
	return 0;
}

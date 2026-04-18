#include<bits/stdc++.h>
using namespace std;	
int a[202];
int f[202][202];
int main()
{
	int n,maxn=0;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		a[i+n]=a[i];
	}	
	for(int i=n+n-1;i>=1;i--)
		for(int j=i+1;j<=n+n;j++)
			for(int k=i;k<j;k++)
				f[i][j]=max(f[i][j],f[i][k]+f[k+1][j]+a[i]*a[k+1]*a[j+1]);
	for(int i=1;i<=n;i++)
		maxn=max(maxn,f[i][i+n-1]);
	cout<<maxn;
	return 0;  
}

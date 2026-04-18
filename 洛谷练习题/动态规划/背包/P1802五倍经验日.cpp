#include<bits/stdc++.h>
using namespace std;
int t,m;
int a[10010],b[10010],f[10010],c[10010];
int main()
{
	cin>>m>>t;
	for(int i=1;i<=m;i++)
		cin>>a[i]>>b[i]>>c[i];
	for(int i=1;i<=m;i++)
	{
		for(int j=t;j>=c[i];j--)
			f[j]=max(f[j]+a[i],f[j-c[i]]+b[i]);
		for(int j=c[i]-1;j>=0;j--)
			f[j]+=a[i];
	}	
	printf("%lld",5ll*f[t]);
	return 0;
}

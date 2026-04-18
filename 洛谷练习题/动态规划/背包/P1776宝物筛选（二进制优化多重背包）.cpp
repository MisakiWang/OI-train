#include<bits/stdc++.h>
using namespace std;
int v[100001],w[100001],f[100001],m;
int main()
{
	int n,k,index=0,a,b;
	cin>>n>>k;
	for(int i=1;i<=n;i++)
	{
		cin>>a>>b>>m;
		for(int j=1;j<=m;j<<=1)
		{
			v[++index]=a*j;
			w[index]=b*j;
			m-=j;
		}
		if(m!=0)
		{
			v[++index]=a*m;
			w[index]=b*m;
		}	
	}	
	for(int i=1;i<=index;i++)
		for(int j=k;j>=w[i];j--)
			f[j]=max(f[j],f[j-w[i]]+v[i]);
	cout<<f[k];
	return 0;
}

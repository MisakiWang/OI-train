#include<bits/stdc++.h>
using namespace std;
int t[51],f[51][1001];
int main()
{
	int n,bh,mh;
	cin>>n>>bh>>mh;
	for(int i=1;i<=n;i++)
		cin>>t[i];
	f[0][bh]=1;
	for(int i=1;i<=n;i++)
		for(int j=mh;j>=0;j--)
		{
			if(j+t[i]<=mh)
				f[i][j]=max(f[i][j],f[i-1][j+t[i]]);
			if(j-t[i]>=0)
				f[i][j]=max(f[i][j],f[i-1][j-t[i]]);
		}
	for(int i=mh;i>=0;i--)
	{
		if(f[n][i]==1)
		{
			cout<<i;
			return 0;
		}
	}
	cout<<-1;
	return 0;
}

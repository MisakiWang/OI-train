#include<bits/stdc++.h>
using namespace std;
int r[10001],c[10001],q[10001],n,tot,t[10001],num[10001][100],f[10001];
int main()
{
	cin>>n;
	for(int i=1,a,b,d;i<=n;i++)
	{
		cin>>a>>b;
		t[a]=b;
		while(cin>>d&&d!=0)c[d]++,r[a]++,num[d][c[d]]=a;
	}
	for(int i=1;i<=n;i++)
		if(!r[i])
			q[++tot]=i,f[i]=t[i];
	while(tot>0)
	{
		int x=q[tot--];
		for(int i=1;i<=c[x];i++)
		{
			r[num[x][i]]--;
			if(!r[num[x][i]])
				q[++tot]=num[x][i];
			f[num[x][i]]=max(f[num[x][i]],f[x]+t[num[x][i]]);
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++)
		ans=max(ans,f[i]);
	cout<<ans;
	return 0;
}

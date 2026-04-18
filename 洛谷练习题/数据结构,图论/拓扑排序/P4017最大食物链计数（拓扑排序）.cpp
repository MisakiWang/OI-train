#include<bits/stdc++.h>
using namespace std;
int mp[5001][5001],r[5001],c[5001],f[5001];
queue<int>q;
int main()
{
	int n,m,a,b,x,ans=0;
	cin>>n>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>a>>b;
		mp[a][b]=1;
		c[a]++;
		r[b]++;
	}
	for(int i=1;i<=n;i++)
		if(r[i]==0)
		{
			q.push(i);
			f[i]=1;
		}
	while(!q.empty())
	{
		x=q.front();
		q.pop();
		for(int i=1;i<=n;i++)
		{
			if(mp[x][i])
			{
				r[i]--;
				f[i]+=f[x];
				f[i]%=80112002;	
				if(r[i]==0)
				{
					q.push(i);
					if(c[i]==0)
						ans=(ans+f[i])%80112002;
				}
			}	
		}
	}
	cout<<ans;
	return 0;
}

#include<bits/stdc++.h>
using namespace std;
int r[1001],st[1001],t[1001],mp[1001][1001],ans;
bool u[1001],v[1001];
int main()
{
	int n,m,k;
	cin>>n>>m;
	for(int i=1;i<=m;i++)
	{
		memset(u,0,sizeof(u));
		cin>>k;
		for(int j=1;j<=k;j++)
			cin>>st[j],u[st[j]]=1;
		for(int j=st[1];j<=st[k];j++)
			if(!u[j])
				for(int g=1;g<=k;g++)
					if(!mp[j][st[g]])
						r[st[g]]++,mp[j][st[g]]=1;
	}
	int top=0;
	for(int i=1;i<=n;i++)
		if(!r[i])
			t[++top]=i,v[i]=1;
	while(top)
	{
		for(int i=1;i<=top;i++)
			for(int j=1;j<=n;j++)
				if(mp[t[i]][j])
					mp[t[i]][j]=0,r[j]--;
		top=0;
		for(int i=1;i<=n;i++)
			if(!v[i]&&!r[i])
				t[++top]=i,v[i]=1;
		ans++;
	}
	cout<<ans;
	return 0;
}

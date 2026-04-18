#include<bits/stdc++.h>
#define mod 100003
using namespace std;
const int maxm=2000001,maxn=1000001;
int tot,h[maxm],ans[maxn],f[maxn],q[maxn];
bool vis[maxn];
struct bian
{
	int next,v;
}b[2000001];
void add(int u,int v)
{
	b[++tot].next=h[u];
	b[tot].v=v;
	h[u]=tot;
}
int main()
{
	int n,m,u,v;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		f[i]=1e9;
	f[1]=0;
	for(int i=1;i<=m;i++)
	{
		cin>>u>>v;
		if(u==v)
			continue;
		add(u,v);
		add(v,u);
	}
	int head=1,tail=1;
	q[tail]=vis[1]=ans[1]=1;
	while(head<=tail)
	{
		int x=q[head++];
		for(int i=h[x];i!=0;i=b[i].next)
		{
			v=b[i].v;
			if(f[v]==f[x]+1)
				ans[v]+=ans[x];
			if(f[v]>f[x]+1)
				f[v]=f[x]+1,ans[v]=ans[x];
			if(!vis[v])
				q[++tail]=v,vis[v]=1;
		}
	}
	for(int i=1;i<=n;i++)
		cout<<ans[i]%mod<<endl;
	return 0;
}

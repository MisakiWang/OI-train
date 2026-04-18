#include<bits/stdc++.h>
using namespace std;
const int maxn=150001,maxm=301,inf=1e9;
long long dist[maxm],t[maxm],a[maxm],b[maxm],f[3][maxn],q[maxn];
long long n,m,d;
int main()
{
	cin>>n>>m>>d;
	t[0]=1;
	for(int i=1;i<=m;i++)
	{
		scanf("%d%d%d",&a[i],&b[i],&t[i]);	
	}
	for(int i=1;i<=m;i++)
		dist[i]=d*(t[i]-t[i-1]);
	for(int i=1;i<=m;i++)
	{
		int head=1,tail=0;
		for(int j=1;j<=min(n,dist[i]);j++)
		{
			while(head<=tail&&f[i&1^1][j]>f[i&1^1][q[tail]])
				tail--;
			q[++tail]=j;
		}
		for(int j=1;j<=n;j++)
		{
			if(j+dist[i]<=n)
			{
				while(head<=tail&&f[i&1^1][q[tail]]<f[i&1^1][j+dist[i]])
					tail--;
				q[++tail]=j+dist[i];
			}
			while(head<=tail&&abs(q[head]-j)>dist[i]) head++;
			int g;
			if(head<=tail)
				g=q[head];
			else
				g=j;
			f[i&1][j]=f[i&1^1][g]+b[i]-abs(j-a[i]);
		}		
	}
	long long ans=-inf;
	for(int i=1;i<=n;i++)
		ans=max(ans,f[m&1][i]);
	cout<<ans;
	return 0;
}

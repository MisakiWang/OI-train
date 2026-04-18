#include<bits/stdc++.h>
using namespace std;
int num,head[5001],minn[5001],sum,f,now=1;
bool u[5001];
int tot;
struct edgea
{
	int next,to,div;
}edge[400001];
void lian(int from,int to,int div)
{
	edge[++num].next=head[from];
	edge[num].to=to;
	edge[num].div=div;
	head[from]=num;
}
int main()
{
	int n,m,x,y,z;
	cin>>n>>m;
	for(int i=1;i<=m;i++)
	{
		cin>>x>>y>>z;
		lian(x,y,z);
		lian(y,x,z);
	}
	memset(minn,0x7f,sizeof(minn));
	minn[1]=0;
	for(int i=head[1];i!=0;i=edge[i].next)
		minn[edge[i].to]=min(minn[edge[i].to],edge[i].div);
	while(++tot<n)
	{
		f=0x7fffffff;
		u[now]=true;
		for(int i=1;i<=n;i++)
		{
			if(!u[i]&&f>minn[i])
			{
				f=minn[i];
				now=i;
			}	
		}
		sum+=f;
		for(int i=head[now];i!=0;i=edge[i].next)
		{
			if(!u[edge[i].to]&&minn[edge[i].to]>edge[i].div)
				minn[edge[i].to]=edge[i].div;
		}
	}
	cout<<sum;
	return 0;
}

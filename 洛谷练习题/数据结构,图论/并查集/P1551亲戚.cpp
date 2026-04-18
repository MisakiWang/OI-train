#include<bits/stdc++.h>
using namespace std;
int f[5001];
int find(int a)
{
	if(f[a]!=a)
		f[a]=find(f[a]);
	return f[a];
}
int main()
{
	int n,m,p,x,y,a,b;
	cin>>n>>m>>p;
	for(int i=1;i<=n;i++)
		f[i]=i;
	for(int j=1;j<=m;j++)
	{
		cin>>x>>y;
		int lx=find(x);
		int ly=find(y);
		f[ly]=lx;
	}
	for(int i=1;i<=p;i++)
	{
		cin>>a>>b;
		if(find(a)==find(b))
			cout<<"Yes"<<endl;
		else
			cout<<"No"<<endl;
	}
	return 0;
}

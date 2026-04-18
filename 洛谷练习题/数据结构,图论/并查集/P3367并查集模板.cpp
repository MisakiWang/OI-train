#include<bits/stdc++.h>
using namespace std;
int f[10001];
int find(int x)
{
	if(f[x]!=x)
		f[x]=find(f[x]);
	return f[x];
}
int main()
{
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		f[i]=i;
	int x,a,b;
	for(int i=1;i<=m;i++)
	{
		cin>>x;
		if(x==1)
		{
			cin>>a>>b;
			int la=find(a);
			int lb=find(b);
			if(la!=lb)
				f[lb]=la;
		}
		if(x==2)
		{
			cin>>a>>b;
			if(find(a)==find(b))
				cout<<"Y"<<endl;
			else
				cout<<"N"<<endl;
		}
	}
	return 0;
}
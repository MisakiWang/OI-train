#include<bits/stdc++.h>
using namespace std;
int f[50001<<3],n,k,num,g,x,y,c[50001];
int find(int x){return f[x]==x?x:f[x]=find(f[x]);}
int main()
{
	cin>>n>>k;
	for(int i=1;i<=n*3;i++)
		f[i]=i;
	for(int i=1;i<=k;i++)
	{
		cin>>g>>x>>y;
		if(x>n||y>n)
		{
			num++;
			continue;
		}
		if(g==1)
		{
			if(find(x+n)==find(y)||find(y+n)==find(x))
			{
				num++;
				continue;
			}
			f[find(x)]=find(y);
			f[find(x+n)]=find(y+n);
			f[find(x+n+n)]=find(y+n+n);
		}
		if(g==2)
		{
			if(find(x)==find(y)||find(y+n)==f[x])
			{
				num++;
				continue;
			}
			f[find(x)]=find(y+n+n);
			f[find(x+n)]=find(y);
			f[find(x+n+n)]=find(y+n);
		}
	}
	cout<<num;
	return 0;
}
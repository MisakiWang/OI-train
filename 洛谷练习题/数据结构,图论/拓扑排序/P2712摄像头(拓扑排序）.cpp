#include<bits/stdc++.h>
using namespace std;
int r[501],c[501],a[501][501],s[501],ans[501];
int tot,num,tmp;
bool v[101];
int main()
{
	int n,x,m,t;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>x;
		s[i]=x;
		v[x]=true;
		cin>>m;
		c[x]=m;
		for(int j=1;j<=m;j++)
		{
			cin>>t;
			a[x][j]=t;
			r[t]++;
		}
	}
	for(int i=1;i<=n;i++)
		if(r[s[i]]==0&&v[s[i]]==true)
			ans[++tot]=s[i];
	while(tot>0)
	{
		tmp=ans[tot];
		tot--;
		num++;
		for(int i=1;i<=c[tmp];i++)
		{
			r[a[tmp][i]]--;
			if(r[a[tmp][i]]==0&&v[a[tmp][i]]==true)
				ans[++tot]=a[tmp][i];
		}
	}
	if(num!=n)
		cout<<n-num;
	else
		cout<<"YES";
	return 0;
}

#include<bits/stdc++.h>
using namespace std;	
int a[202],ans;
int t[202],lu[202];
bool f[202];
int main()
{
	int n,x,y;
	cin>>n>>x>>y;
	f[x]=1;
	if(x==y)
	{
		cout<<0;
		return 0;
	}
	for(int i=1;i<=n;i++)
		cin>>a[i];
	int top=0,tail=1;
	t[tail]=x;
	do
	{
		top++;
		if(t[top]==y)
			break;
		if(t[top]+a[t[top]]<=n&&f[t[top]+a[t[top]]]==0)
		{
		
			t[++tail]=t[top]+a[t[top]];
			f[t[top]+a[t[top]]]=1;
			lu[t[top]+a[t[top]]]=lu[t[top]]+1;
		}
		if(t[top]-a[t[top]]>=1&&f[t[top]-a[t[top]]]==0)
		{
			t[++tail]=t[top]-a[t[top]];
			f[t[top]-a[t[top]]]=1;
			lu[t[top]-a[t[top]]]=lu[t[top]]+1;
		}
	}while(top<tail);
	if(lu[y]==0)
		cout<<-1;
	else
		cout<<lu[y];
	return 0;
}

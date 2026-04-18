#include<bits/stdc++.h>
using namespace std;
int a[1000000];
int n,m;
bool check(int x)
{
	int tot=0,k=0;
	for(int i=1;i<=n+1;i++)
	{
		if(a[i]-a[k]<x)
		{
			tot++;
		}
		else
		{
			k=i;
			
		}	
	}
	if(tot>m)
			return false;
		else
			return true;
}
int main()
{
	int len;
	cin>>len>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	a[n+1]=len;
	int l,r,mid,ans;
	l=1;
	r=len;
	while(l<=r)
	{
		mid=(l+r)/2;
		if(check(mid))
		{
			ans=mid;
			l=mid+1;
		}
		else
			r=mid-1;
	}
	cout<<ans;
	return 0;
}

#include<bits/stdc++.h>
using namespace std;
int a[100001],m,n;
bool check(int b)
{
	int num=0,sum=0;
	for(int i=1;i<=n;i++)
	{
		if(sum+a[i]<=b)
			sum+=a[i];
		else
		{
			sum=a[i];
			num++;
		}
	}
	if(num>=m)
		return 1;
	else
		return 0;
}
int main()
{
	int x=0,l=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++)	
	{
		cin>>a[i];
		x+=a[i];
		l=max(l,a[i]);
	}	
	int r=x,mid;
	while(l<=r)
	{
		mid=(l+r)/2;
		if(check(mid))
			l=mid+1;
		else
			r=mid-1;
	}
	cout<<l;
	return 0;
}

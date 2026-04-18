#include<bits/stdc++.h>
using namespace std;
long long a[100001];	
long long n,m,l,r;
bool check(int x)
{
	int sum=1;
	int rgt=a[1]+x;
	for(int i=2;i<=n;i++)
	{
		if(a[i]<rgt)	
			continue;
		++sum;
		rgt=a[i]+x;
	}
	return sum<m;
}
int main()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		r=max(r,a[i]);
	}
	sort(a+1,a+1+n);	
	while(l<=r)
	{
		long long mid=(l+r)/2;
		if(check(mid))
			r=mid-1;
		else
			l=mid+1;
	}
	cout<<r;
	return 0;
}

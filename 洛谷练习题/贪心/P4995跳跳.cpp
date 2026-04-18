#include<bits/stdc++.h>
using namespace std;
int a[310];
int main()
{
	unsigned long long n,ans=0,b;
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	sort(a+1,a+1+n);
	ans=a[n]*a[n];
	int l=1,r=n;
	b=r;
	while(l<r)
	{
		ans+=abs(a[r]-a[l])*abs(a[r]-a[l]);
		if(b==r)
		{
			r--;
			b=l;
			continue;
		}
		if(b==l)
		{
			l++;
			b=r;
			continue;
		}
	}
	cout<<ans;
	return 0;
}

#include<bits/stdc++.h>
using namespace std;
int a[100001];
int main()
{
	long long n,x,sum=0;
	cin>>n>>x;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int i=1;i<=n;i++)
	{
		if(a[i]+a[i-1]>x)
		{
			sum+=a[i]+a[i-1]-x;
			a[i]=a[i]-(a[i]+a[i-1]-x);
		}
	}
	cout<<sum;
	return 0;
}

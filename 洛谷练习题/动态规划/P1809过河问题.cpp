#include<bits/stdc++.h>
using namespace std;
int f[100001],a[100001];
int main()
{
	int n;
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	sort(a+1,a+1+n);
	f[1]=a[1];
	f[2]=a[2];
	f[3]=a[3]+a[1]+a[2];
	for(int i=4;i<=n;i++)
		f[i]=min(f[i-1]+a[i]+a[1],f[i-2]+a[i]+a[1]+a[2]*2);
	cout<<f[n];
	return 0;
}

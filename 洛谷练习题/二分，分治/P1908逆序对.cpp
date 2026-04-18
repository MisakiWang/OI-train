#include<bits/stdc++.h>
using namespace std;
unsigned long long a[1000000],b[1000000];
unsigned long long k,ans;
int msort(int l,int r)
{
	if(l==r)
		return 0;
	unsigned long long mid=(l+r)/2;
	msort(l,mid);
	msort(mid+1,r);
	int i=l,j=mid+1,k=l;
	while(i<=mid&&j<=r)
	{
		if(a[i]<=a[j])
		{
			b[k]=a[i];
			k++;
			i++;
		}
		else
		{
			b[k]=a[j];
			k++;
			j++;
			ans+=mid-i+1;
		}
	}
	while(i<=mid)
	{
		b[k]=a[i];
		k++;
		i++;
	}
	while(j<=r)
	{
		b[k]=a[j];
		k++;
		j++;
	}
	for(int i=l;i<=r;i++)
		a[i]=b[i];
}
int main()
{
	unsigned long long n;
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	msort(1,n);
	cout<<ans;
	return 0;
}

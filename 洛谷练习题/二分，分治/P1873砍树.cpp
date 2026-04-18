#include<bits/stdc++.h>
using namespace std;
int a[1000001];
int main()
{
	long long n,m,max=-1,min=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		if(a[i]>max)
			max=a[i];
	}	
	long long mid,sum=0;
	while(min<=max)
	{
		sum=0;
		mid=(max+min)/2;
		for(int i=1;i<=n;i++)
			if(a[i]>mid)
				sum+=a[i]-mid;
		if(sum<m)
			max=mid-1;
		else
			min=mid+1;
	}
	cout<<min-1;
	return 0;
}

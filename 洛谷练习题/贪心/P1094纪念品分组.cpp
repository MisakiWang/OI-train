#include<bits/stdc++.h>
using namespace std;
int a[30002];
bool b[30002];
int main()
{
	int v,n,ans=0,l=1;
	cin>>v>>n;
	int r=n;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	sort(a+1,a+1+n);
	while(l<=r)//让价值最大的和价值最小的放在一组，如果放不下，取价值大的单独一组 
	{
		if(a[l]+a[r]<=v)
		{
			ans++;
			l++;
			r--;
		}	
		else
		{
			ans++;
			r--;
		}
	}
	cout<<ans;
	return 0;
} 

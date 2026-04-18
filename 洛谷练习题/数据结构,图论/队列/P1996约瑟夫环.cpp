#include<bits/stdc++.h>
using namespace std;
int main()
{
	int n,m;
	cin>>n>>m;
	int t=1,j=n;
	int a[n+1];
	for(int i=1;i<n;i++)
		a[i]=i+1;
	a[n]=1;
	while(n--)
	{
		while(t<m)
		{
			j=a[j];
			t++;
		}	
		cout<<a[j]<<" ";
		a[j]=a[a[j]];
		t=1;
	}
	return 0;
}

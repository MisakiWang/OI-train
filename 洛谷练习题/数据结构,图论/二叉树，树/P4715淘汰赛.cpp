#include<bits/stdc++.h>
using namespace std;
struct country
{
	int index;
	int x;
}c[1<<8];
int main()
{
	int n,t=0;
	cin>>n;
	int k=1;
	k<<=n;
	int a[1<<n+1];
	for(int i=k;i<k*2;i++)
	{
		cin>>c[i].x;
		c[i].index=++t;
	}	
	for(int i=k-1;i>0;i--)
	{
		if(c[i*2].x>c[i*2+1].x)
		{
			c[i].x=c[i*2].x;
			c[i].index=c[i*2].index;
		}	
		else
		{
			c[i].x=c[i*2+1].x;
			c[i].index=c[i*2+1].index;
		}
	}
	if(c[2].x>c[3].x)
		cout<<c[3].index;
	else
		cout<<c[2].index;
	return 0;
}

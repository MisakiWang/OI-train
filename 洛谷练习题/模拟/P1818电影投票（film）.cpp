#include<bits/stdc++.h>
using namespace std;
long double x,y,ans;
long long n;
int main()
{
	while(cin>>x>>y>>n)
	{
		if(x==y)
		{
			cout<<0<<endl;
			continue;
		}
		if(x+0.04999999999999>10)
			x=10;
		else	
			x=x+0.04999999999999;
		if(y+0.0499999999999>10)
			y=10;
		else
			y=y+0.04999999999999;
		long long f=x*n;
		ans=((long double)(f-n*y))/(long double)(y-1);
		cout<<(long long)ceil(ans)<<endl;
	}	
	return 0;
}

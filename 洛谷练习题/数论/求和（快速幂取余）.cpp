#include<bits/stdc++.h>
using namespace std;
const int mod=10000;
long long sum[10001];	
int work(int x,int y)
{
	int z=1;
		while(y)
		{
			if(y&1)
				z=x*z%mod;
			x=x*x%mod;
			y>>=1;
		}
	return z%mod;
}
int main()
{
	int n;
	cin>>n;
	while(n--)
	{
		long long a,b,ans;
		cin>>a>>b;
		for(int i=1;i<=10000;i++)//Ô¤´¦Àí 
		{
			sum[i]=(sum[i-1]+work(i,b))%mod;
		}
		ans=(a/10000*sum[10000]+sum[a%10000])%mod;	
		printf("%lld\n",ans);
	}
	return 0;
}

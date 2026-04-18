#include<bits/stdc++.h>
using namespace std;
unsigned long long b,p,k,ans=1,a,c;
int main()
{
	cin>>b>>p>>k;
	a=b;
	c=p;
	while(p>0)
	{
		if(p%2==1)
			ans=ans*b%k;
		b=b*b%k;
		p>>=1;
	}
	printf("%lld^%lld mod %lld=%lld\n",a,c,k,ans%k);
	return 0;
}


#include<bits/stdc++.h>
using namespace std;
unsigned long long b,p,k,ans=1,a,c;
int main()
{
	cin>>b>>p>>k;
	a=b;
	c=p;
	while(p)
	{
		if(p&1)
			ans=ans*b%k;
		b=b*b%k;
		p>>=1;
	}
	printf("%lld^%lld mod %lld=%lld\n",a,c,k,ans%k);
	return 0;
}

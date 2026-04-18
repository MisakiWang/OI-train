#include<bits/stdc++.h>
using namespace std;
int main()
{
	int n,m;
	cin>>n;
	m=n;
	for(int i=2;i<=sqrt(m);i++)
		if(n%i==0)
		{
			while(n%i==0)
			{
				cout<<i<<" ";
				n/=i;
				cout<<n<<" ";
			}
		}
	if(n>1)
		cout<<n;
	return 0;
}

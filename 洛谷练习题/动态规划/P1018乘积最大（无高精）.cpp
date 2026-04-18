#include<bits/stdc++.h>
using namespace std;
unsigned long long f[41][41];
unsigned long long a[41][41];
int main()
{
	unsigned long long n,k,s;
	cin>>n>>k;
	cin>>s;
	for(int i=n;i>=1;i--)	
	{
		a[i][i]=s%10;
		s/=10;
	}
	for(int i=2;i<=n;i++)
		for(int j=i-1;j>=1;j--)
			a[j][i]=a[j][i-1]*10+a[i][i];
	for(int i=1;i<=n;i++)
		f[i][0]=a[1][i];
	for(int g=1;g<=k;g++)
		for(int i=g+1;i<=n;i++)
			for(int j=g;j<i;j++)
				f[i][g]=max(f[i][g],f[j][g-1]*a[j+1][i]);
	cout<<f[n][k];
	return 0;
}

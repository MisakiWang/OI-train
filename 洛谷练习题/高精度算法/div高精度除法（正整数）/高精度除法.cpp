#include<bits/stdc++.h>
using namespace std;
int c[1000001];
int main()
{
	string a,b,k;
	int d=10;
	cin>>a>>b;
	int w;
	a[0]=a.length();
	b[0]=b.length();
	c[0]=a[0]-b[0]+2;
	for(int i=c[0];i>=1;i--)
	{
		int w=i-1;
		k=b;
		while(w>=1)
		{
			k*=d;
			w--;
		}
		while(a>k)
		{
			a-=k;
			c[i]++;
		}
	}
	while(c[c[0]]==0&&c[0]>1)
		c[0]--;
	for(int i=c[0];i>=1;i--)
		cout<<c[i];
}

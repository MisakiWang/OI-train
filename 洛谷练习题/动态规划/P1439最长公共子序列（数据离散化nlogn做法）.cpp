#include<bits/stdc++.h>
using namespace std;
int a[100001],b[100001];
int c[100001],f[100001],len;
int main()
{
	int n;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		c[a[i]]=i;
	}
	for(int i=1;i<=n;i++)
		cin>>b[i];
	f[++len]=c[b[1]];
	for(int i=2;i<=n;i++)
	{
		int k=upper_bound(f+1,f+1+len,c[b[i]])-f;
		f[k]=c[b[i]];
		if(k>len)
			len++;
	}
	cout<<len;
	return 0;
}

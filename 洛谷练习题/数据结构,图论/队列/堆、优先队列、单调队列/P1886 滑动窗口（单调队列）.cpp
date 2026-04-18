#include<bits/stdc++.h>
using namespace std;
int a[1000001],q[1000001],n,k;
void minn()
{
	int h=1,t=0;
	for(int i=1;i<=n;i++)
	{
		while(h<=t&&q[h]+k<=i)h++;
		while(h<=t&&a[i]<a[q[t]])t--;
		q[++t]=i;
		if(i>=k)cout<<a[q[h]]<<" ";
	}
	cout<<endl;
}
void maxn()
{
	memset(q,0,sizeof(q));
	int h=1,t=0;
	for(int i=1;i<=n;i++)
	{
		while(h<=t&&q[h]+k<=i)h++;
		while(h<=t&&a[i]>a[q[t]])t--;
		q[++t]=i;
		if(i>=k)cout<<a[q[h]]<<" ";
	}
}
int main()
{
	cin>>n>>k;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	minn();
	maxn();
	return 0;
}

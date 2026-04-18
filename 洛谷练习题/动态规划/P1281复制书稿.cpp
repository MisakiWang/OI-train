#include<bits/stdc++.h>
using namespace std;
int a[501],f[501][501],d[501];
int k,m;
int print(int i,int j)
{
	int t,x;
	if(j==0)
		return 0;
	if(j==1)
	{
		cout<<1<<" "<<i<<endl;
		return 0;
	}
	t=i;
	x=a[i];
	while(x+a[t-1]<=f[k][m])
	{
		x+=a[t-1];
		t--;
	}
	print(t-1,j-1);
	cout<<t<<" "<<i<<endl;
}
int main()
{
	cin>>m>>k;
	for(int i=1;i<=500;i++)
		for(int j=1;j<=500;j++)
			f[i][j]=1000000;
	for(int i=1;i<=m;i++)
	{
		cin>>a[i];
		d[i]=d[i-1]+a[i];
		f[1][i]=d[i];
	}
	for(int i=2;i<=k;i++)
		for(int j=1;j<=m;j++)
			for(int g=1;g<=j-1;g++)
				if(max(f[i-1][g],d[j]-d[g])<f[i][j])
					f[i][j]=max(f[i-1][g],d[j]-d[g]);
	print(m,k);
	return 0;
}

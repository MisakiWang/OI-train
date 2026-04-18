#include<bits/stdc++.h>
using namespace std;
int main()
{
	int a[101][101],b[101][101],c[101][101],d[101];
	int f,v,k,max;
	cin>>f>>v;
	for(int i=1;i<=f;i++)
		for(int j=1;j<=v;j++)
			cin>>a[i][j];
	memset(b,128,sizeof(b));
	for(int i=1;i<=v-f+1;i++)
		b[1][i]=a[1][i];
	for(int i=2;i<=f;i++)
		for(int j=i;j<=v-f+i;j++)
			for(k=i-1;k<=j-1;k++)
				if(b[i-1][k]+a[i][j]>b[i][j])
				{
					b[i][j]=b[i-1][k]+a[i][j];
					c[i][j]=k;
				}
	max=-2100000000;
	for(int i=f;i<=v;i++)
		if(b[f][i]>max)
		{
			max=b[f][i];
			k=i;
		}
	cout<<max<<endl;
	for(int i=1;i<=f;i++)
	{
		d[i]=k;
		k=c[f-i+1][k];
	}
	for(int i=f;i>=2;i--)
		cout<<d[i]<<" ";
	cout<<d[1]<<endl;
	return 0;
}

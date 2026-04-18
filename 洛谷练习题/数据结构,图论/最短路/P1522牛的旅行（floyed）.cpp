#include<bits/stdc++.h>
using namespace std;
double f[151][151],m[151],x[151],y[151],re,maxn=1e12,t,minn=1e20;
double ji(int i,int j)
{
	return sqrt((x[i]-x[j])*(x[i]-x[j])+(y[i]-y[j])*(y[i]-y[j]));
}
int main()
{
	int n;
	char c;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>x[i];
		cin>>y[i];
	}
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
		{
			cin>>c;
			if(c=='1')
				f[i][j]=ji(i,j);
			else
				f[i][j]=maxn;
		}
	for(int k=1;k<=n;k++)
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				if(i!=j&&i!=k&&j!=k)
					if(f[i][k]<maxn&&f[k][j]<maxn)
						if(f[i][j]>f[i][k]+f[k][j])
							f[i][j]=f[i][k]+f[k][j];
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			if(f[i][j]<maxn&&m[i]<f[i][j])
				m[i]=f[i][j];
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			if(f[i][j]>=maxn&&i!=j)
			{
				t=ji(i,j);
				minn=min(minn,m[i]+m[j]+t);	
			}
	for(int i=1;i<=n;i++)
		minn=max(minn,m[i]);
	printf("%.6lf",minn);
	return 0;
}

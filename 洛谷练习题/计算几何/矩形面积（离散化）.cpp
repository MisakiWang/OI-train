#include<bits/stdc++.h>
using namespace std;
struct dain
{
	int x1,x2,y1,y2;
}a[110];
int n;
long long ans,s;
int x[210],y[210];
bool p[210][210];
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
	{
		scanf("%d%d%d%d",&a[i].x1,&a[i].y1,&a[i].x2,&a[i].y2);
		x[i*2]=a[i].x1;
		x[i*2-1]=a[i].x2;
		y[i*2]=a[i].y1;
		y[i*2-1]=a[i].y2;
	}
	sort(&x[1],&x[n*2+1]);
	sort(&y[1],&y[n*2+1]);
	for(int i=1;i<=n;i++)
		for(int j=1;j<n*2;j++)
		{
			if(a[i].x2<=x[j])
				break;
			if(a[i].x1>=x[j+1])
				continue;
			for(int g=1;g<n*2;g++)
			{
				if(a[i].y2<=y[g])
					break;
				if(a[i].y1>=y[g+1])
					continue;
				p[j][g]=1;
			}
		}
	for(int i=1;i<n*2;i++)
	{
		s=x[i+1]-x[i];
		for(int j=1;j<n*2;j++)
			if(p[i][j])
				ans+=s*(y[j+1]-y[j]);
	}
	cout<<ans<<endl;
	return 0;
}

#include<bits/stdc++.h>
using namespace std;
int n;
double t[1000005],v[1000005],a,d,ans[10000005],s[1000005];
int main()
{
	cin>>n>>a>>d;
	for(int i=1;i<=n;i++)
	cin>>t[i]>>v[i];
	for(int i=1;i<=n;i++)
	{
		if(d-(v[i]/a)*(v[i]/2)>=0)
		ans[i]=t[i]+(v[i]/a)+(d-(v[i]/a)*(v[i]/2))/v[i];
		else
		{
			ans[i]=t[i]+sqrt(d*2/a);
		}
		if(ans[i]<ans[i-1])
		ans[i]=ans[i-1];
	}
	for(int i=1;i<=n;i++)
	{
		ans[i]*=10000;
		ans[i]=floor(ans[i]);	
		ans[i]/=10000;
		printf("%.4lf\n",ans[i]);
	}		
	return 0;
}

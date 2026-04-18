#include<bits/stdc++.h>
using namespace std;
bool b[100]={0},d[100]={0},c[100]={0};
int n,a[100],ans;
void dfs(int i)
{
	int j;
	for(int j=1;j<=n;j++)
		if((!b[j])&&(!c[i+j])&&(!d[i-j+n]))
		{
			a[i]=j;
			b[j]=1;
			c[i+j]=1;//标记对角线 
			d[i-j+n]=1;//标记对角线 
			if(i==n)
			{
				ans++;
				if(ans<=3)
				{
					for(int g=1;g<=n;g++)
						cout<<a[g]<<" ";
					cout<<endl;
				}
			}
			else
				dfs(i+1);
			b[j]=0;//回溯 
			c[i+j]=0;
			d[i-j+n]=0;
		}
}
int main(){

	cin>>n;
	dfs(1);
	cout<<ans;
	return 0;
}

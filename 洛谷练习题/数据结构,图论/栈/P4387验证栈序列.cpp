#include<bits/stdc++.h>
using namespace std;
int main()
{
	int n;
	cin>>n;
	while(n--)
	{
		bool flag=0;
		int m,top=0,t=1;
		cin>>m;
		int a[m+1],b[m+1],f[m+1];
		for(int i=1;i<=m;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		for(int i=1;i<=m;i++)
		{
			f[++top]=a[i];
			while(f[top]==b[t]&&t<=m&&top>=0)
			{
				top--;
				t++;
			}	
			if(i==m&&t<m)
				flag=1;
		}
		if(flag)
			cout<<"No"<<endl;
		else
			cout<<"Yes"<<endl;
	}
	return 0;
}

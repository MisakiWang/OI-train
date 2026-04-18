#include<bits/stdc++.h>
using namespace std;
string s;
char a[10001][101],c[101];
bool flag;
int main()
{
	int n,l,num=1;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>s;
		l=s.length();
		for(int j=0;j<l;j++)
			c[j]=s[j];
		sort(c,c+l);
		if(i==1)
		{
			for(int j=0;j<l;j++)
				a[1][j]=c[j];
		}
		else
		{
			flag=0;
			for(int j=1;j<=num;j++)
				if(strcmp(c,a[j])==0)
				{
					flag=1;
					break;
				}	
			if(flag==0)
			{
				num++;
				for(int j=0;j<l;j++)
					a[num][j]=c[j];
			}
		}
	}
	cout<<num;
	return 0;
}

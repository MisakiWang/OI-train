#include<bits/stdc++.h>
using namespace std;
bool z[100001];
int w[100001];
int p[100001][300];
char s;	
int n,m,b;
void check(int i)
{
		int temp=i,t=0;
		for(int j=2;j<=ceil(sqrt(i));j++)
		{
			if(temp%j==0)
			{
				while(temp%j==0)
				{
					p[i][t++]=j;
					temp/=j;
				}
			}
		}
		if(temp>1)
			p[i][t]=temp;
}
int main()
{
	memset(p,0,sizeof(p));
	cin>>n>>m;
	p[0][0]=1;
	p[1][0]=1;
	for(int i=2;i<=100001;i++)
		check(i);
	for(int i=1;i<=m;i++)
	{
		b=0;
		cin>>s;
		cin>>b;
		if(s=='+')
		{
			if(z[b])
			{
				cout<<"Already on"<<endl;
				continue;
			}
			bool flag=1;	
			for(int j=0;p[b][j]!=0;j++)
			{
				if(w[p[b][j]])
				{
					cout<<"Conflict with "<<w[p[b][j]]<<endl;
					flag=0;
					break;
				}	
			}
			if(flag)
			{
				z[b]=1;
				for(int g=0;p[b][g]!=0;g++)
					w[p[b][g]]=b;
				cout<<"Success"<<endl;
			}
		}
		else
		{
			if(s=='-')
			{
			if(z[b]==0)
			{
				cout<<"Already off"<<endl;
				continue;
			}
			else
			{
				z[b]=0;
				for(int g=0;p[b][g]!=0;g++)
						w[p[b][g]]=0;
				cout<<"Success"<<endl;
				continue;
			}	
			}
		}
	}
	return 0;
}

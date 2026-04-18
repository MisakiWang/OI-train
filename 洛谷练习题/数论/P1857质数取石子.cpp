#include<bits/stdc++.h>
using namespace std;
int f[20001],s[3000],fb[20001];
int prime[20001],n,t;
void su()
{
	for(int i=2;i<=20000;i++)
	{
		if(prime[i]==0)
		{
			prime[i]=i;
			s[++t]=i;
		}
		for(int j=1;j<=t;j++)
		{
			if(prime[i]<s[j]||s[j]*i>20000)
				break;
			prime[s[j]*i]=s[j];
		}	
	}
}
int main()
{
	su();
	f[0]=0;
	f[1]=0;
	f[2]=1;
	f[3]=1;
	fb[0]=0;
	fb[1]=0;
	fb[2]=1;
	fb[3]=1;
	for(int i=4;i<=20000;i++)
	{
		int flag=0;
		for(int j=1;j<=t&&s[j]<=i;j++)
			if(f[i-s[j]]==0)
			{
				flag=1;
				f[i]=1;
				break;
			}
		if(flag==0)
			f[i]=0;
		if(f[i]==1)
		{
			int min=200000;
			for(int j=1;j<=t&&s[j]<=i;j++)
				if(f[i-s[j]]==0)
					if(fb[i-s[j]]<min)
						min=fb[i-s[j]];
			fb[i]=min+1;
		}
		else
		{
			int max=0;
			for(int j=1;j<=t&&s[j]<=i;j++)
				if(fb[i-s[j]]>max)
					max=fb[i-s[j]];
			fb[i]=max+1;
		}
	}
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		int a;
		cin>>a;
		if(f[a]==0)
			cout<<-1<<endl;
		else
			cout<<fb[a]<<endl;
	}
	return 0;
}

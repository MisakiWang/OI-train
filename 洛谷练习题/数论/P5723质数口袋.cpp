#include<bits/stdc++.h>
using namespace std;
int v[100005],s[100005];
int main() 
{
	int sum=0,t=0,n,i=2;
	cin>>n;
	while(i<=n)
	{
		if(v[i]==0)
		{
			v[i]=i;
			s[++t]=i;
		}
		for(int j=1;j<=t;j++)
		{
			if(v[i]<s[j]||i*s[j]>n)
				break;
			v[i*s[j]]=s[j];
		}
		i++;
	}
	for(int g=1;g<=t-1;g++)
	{
		cout<<s[g]<<" ";
		
	}	
	return 0;
}

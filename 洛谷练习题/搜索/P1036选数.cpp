#include<bits/stdc++.h>
using namespace std;
long long ans;
int n,k;
int a[25];
bool check(int x)
{
    for(int i=2;i*i<=x;i++)
        if(x%i==0)
            return false;
    return true;
}
void dfs(int x,int sum,int s)
{
	if(x==k)
	{
		if(check(sum))
			ans++;
		return;
	}	
	for(int i=s;i<n;i++)
		dfs(x+1,sum+a[i],i+1);
	return;
}
int main()
{
	cin>>n>>k;
	for(int i=0;i<n;i++)
		cin>>a[i];
	dfs(0,0,0);
	cout<<ans;
	return 0;
}

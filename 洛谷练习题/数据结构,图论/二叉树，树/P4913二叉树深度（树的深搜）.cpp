#include<bits/stdc++.h>
using namespace std;
struct shu
{
	int l,r;
}s[1000001];
int ans;
void dfs(int t,int step)
{
	if(t=0)
		return;
	ans=max(ans,step);
	dfs(s[t].l,step+1);
	dfs(s[t].r,step+1);
}
int main()
{
	int n;
	cin>>n;
	for(int i=1;i<=n;i++)
		cin>>s[i].l>>s[i].r;
	dfs(1,1);
	cout<<ans;
	return 0;
}

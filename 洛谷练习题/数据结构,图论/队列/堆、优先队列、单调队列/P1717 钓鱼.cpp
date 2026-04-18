#include<bits/stdc++.h>
using namespace std;
int f[26],d[26],t[26];
int tt,t1,maxn,ans,n,h;
priority_queue<pair<int,int> >heap;
int main()
{
	cin>>n;
	cin>>h;
	for(int i=1;i<=n;i++)
		cin>>f[i];
	for(int i=1;i<=n;i++)
		cin>>d[i];
	for(int i=1;i<n;i++)
	{
		cin>>t[i];
		t[i]*=5;
	}	
	for(int k=1;k<=n;k++)
	{
		tt=h*60-t1;
		ans=0;
		for(int i=1;i<=k;i++)
			heap.push(make_pair(f[i],i));
		while(tt>0&&heap.top().first>0)
		{
			pair<int,int>a=heap.top();
			heap.pop();
			ans+=a.first;
			a.first-=d[a.second];
			heap.push(a);
			tt-=5;
		}
		maxn=max(maxn,ans);
		t1+=t[k];
	}
	cout<<maxn;
	return 0;
}

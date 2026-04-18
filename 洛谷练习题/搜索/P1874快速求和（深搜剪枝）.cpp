#include<bits/stdc++.h>
using namespace std;
const int inf=100000000;
int g[101][101];
int n,len,ans=inf;
string s;
void read()
{
	int i,j;
	cin>>s>>n;
	len=s.size();
	for(i=1;i<=len;i++)
		g[i][i]=s[i-1]-'0';
	for(i=1;i<len;i++)
		for(j=i+1;j<=len;j++)
		{
			g[i][j]=g[i][j-1]*10+g[j][j];//预处理数字 
			if(g[i][j]>inf)
				g[i][j]=inf;//当值大于inf时，把他直接赋值成inf，不影响结果 
		}
}
void dfs(int i,int last,int p,int sum)//搜索到底i位，上一个加号在last位置，已经加了p个加号，部分和为sum 
{
	if(sum+g[last+1][i]>n)//已算出的部分大于N，则之后的也不可能符合，剪枝 
		return;
	if(sum+g[last+1][len]<n)//已经算出的部分加上i+1-N这一段的最大值（即i+1-N不添加等号）仍然小于N，剪枝 
		return;
	if(p>ans)//已经添加的加号个数大于当前最优解，剪枝 
		return;
	if(i==len)//边界 
	{
		sum+=g[last+1][len];
		if(sum==n)
			if(p<ans)
				ans=p;
		return;
	}
	dfs(i+1,last,p,sum);//i位置不放加号 
	int j=g[last+1][i];
	dfs(i+1,i,p+1,sum+j);//i位置放加号 
}
int main()
{
	read();
	dfs(1,0,0,0);
	if(ans==inf)
		cout<<-1;
	else
		cout<<ans<<endl;
	return 0;
}
//本题可用动态规划做，类似于石子合并 

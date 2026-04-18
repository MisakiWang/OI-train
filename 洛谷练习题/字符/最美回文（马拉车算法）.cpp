#include<bits/stdc++.h>
using namespace std;	
const int MAXN=1e+6+10;
int a[27+'a'+10];
char s[MAXN],t[MAXN*2+100];
int len;
int sum[MAXN<<1],f[MAXN<<1];
int r,ans,l;
int main()
{
	for(int i=0;i<=25;i++)
		cin>>a[i];
	scanf("%s",s+1);
	len=strlen(s+1);
	for(int i=1;i<=len;i++)
	{
		t[i*2]=s[i];
		t[i*2-1]='~';
	}
	t[0]='{';
	t[len*2+1]='~';
	len=len*2+1;
	t[len+1]='}';//对原串进行预处理，在每个字母两边加同一个字符，最两端加不同的字符做边界 
	for(int i=1;i<=len;i++)
		sum[i]=sum[i-1]+a[t[i]-'a'];//计算美丽值的前缀和 
	for(int i=1;i<=len;i++)
	{
		if(i>r)//i比r大所以初值为1，后朴素向两边求回文半径 
			f[i]=1;	
		else
			f[i]=min(r-i,f[r-i+l]);//i在l和r内，回文半径为i为l，r对称点的回文半径和i到r的最小值 
		while(t[i+f[i]]==t[i-f[i]])//无论何种情况都可以再进行朴素算法 
				f[i]++;
		if(i+f[i]>r)//如果最右的回文半径大于r，更新r和l 
		{
			r=i+f[i];
			l=i-f[i];
		}	
		ans=max(ans,sum[i+f[i]-1]-sum[i-f[i]]);//每次进行一次美丽值判断 
	}
	cout<<ans;
	return 0;
}

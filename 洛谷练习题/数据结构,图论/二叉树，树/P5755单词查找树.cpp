#include<bits/stdc++.h>
using namespace std;
string a[32768];
int n,j,len,sum;
int main()
{
	while(cin>>a[++n]);
	n--;
	len=a[1].size();
	sort(a+1,a+1+n);
	for(int i=2;i<=n;i++)
	{
		j=0;
		while(a[i][j]==a[i-1][j]&&j<a[i-1].size())
			j++;
		sum+=a[i].size()-j;
	}
	cout<<sum+1;
	return 0;
}

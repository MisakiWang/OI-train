#include<bits/stdc++.h>
using namespace std;
int f[2001][2001];
char a[2001],b[2001];
int la,lb;
int main()
{
	scanf("%s%s",a,b);
	la=strlen(a);
	lb=strlen(b);
	for(int i=1;i<=la;i++)
		f[i][0]=i;
	for(int i=1;i<=lb;i++)
		f[0][i]=i;
	for(int i=1;i<=la;i++)
		for(int j=1;j<=lb;j++)
		{
			if(a[i-1]==b[j-1])
				f[i][j]=f[i-1][j-1];
			else
				f[i][j]=min(min(f[i-1][j],f[i][j-1]),f[i-1][j-1])+1;
		}
	printf("%d\n",f[la][lb]);
	return 0;
}

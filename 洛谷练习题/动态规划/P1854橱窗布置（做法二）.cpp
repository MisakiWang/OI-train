#include<bits/stdc++.h>
using namespace std;
int a[101][101],b[101][101];
void print(int i,int j)
{
	int n;
	if(i>0)
	{
		n=i;
		while(b[i][n]!=j)
			n++;
		print(i-1,j-a[i][n]);
		cout<<n<<" ";
	}
}
int main()
{
	int f,v;
	cin>>f>>v;
	for(int i=1;i<=f;i++)
		for(int j=1;j<=v;j++)
			cin>>a[i][j];
	memset(b,128,sizeof(b));
	for(int i=0;i<101;i++)
		b[0][i]=0;
	for(int i=1;i<=f;i++)
		for(int j=i;j<=v-f+i;j++)
		{
			for(int k=i;k<=j;k++)
				b[i][j]=max(b[i][j],b[i-1][k-1]+a[i][k]);
		}
	int c=-1000000;
	for(int i=f;i<=v;i++)
		if(b[f][i]>c)
			c=b[f][i];
	cout<<c<<endl;
	print(f,c);
	return 0;
}

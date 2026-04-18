#include<bits/stdc++.h>
using namespace std;
int dx[8]={1,1,2,2,-1,-1,-2,-2};
int dy[8]={2,-2,1,-1,2,-2,1,-1};
int a[401][401];
int b[1600002][4];
int main()
{
	int n,m,x,y,head=1,tail=1;
	memset(a,-1,sizeof(a));
	cin>>n>>m>>x>>y;
	a[x][y]=0;
	b[1][1]=x;
	b[1][2]=y;
	b[1][3]=0;
	while(head<=tail)
	{
		for(int i=0;i<=7;i++)
		{
			int xx=b[head][1]+dx[i];
			int yy=b[head][2]+dy[i];
			if(xx>0&&yy>0&&xx<=n&&yy<=m&&a[xx][yy]==-1)
			{
				a[xx][yy]=b[head][3]+1;
				tail++;
				b[tail][1]=xx;
				b[tail][2]=yy;
				b[tail][3]=a[xx][yy];
			}
		}
		head++;
	}
	for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++)
            printf("%-5d", a[i][j]);
        printf("\n");
}
	return 0;
}

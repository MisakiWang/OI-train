#include<bits/stdc++.h>
using namespace std;
int n,m,x,k,f[100005][30];//前面表示当前的球员，后面的为状态 
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
		scanf("%d",&f[i][0]);//记录当前的球员的最喜欢的队友，不传球所以第二维为0 
	for(int j=1;j<30;j++) //倍增 
		for(int i=1;i<=n;i++)//先枚举当前踢球状态下，从每一位球员开始会踢到那一个球员 
				f[i][j]=f[f[i][j-1]][j-1];//状态转移 
	scanf("%d",&m);
	while(m--)
	{
		scanf("%d%d",&x,&k);
		int t=0;
		while(k)
		{
			if(k&(1<<t))//判断此时的倍增状态下踢或不踢 
			{
				x=f[x][t];
				k-=1<<t;//次数减去1左移t位 
			}	
			t++;//枚举下一个状态 
		}
		printf("%d\n",x);
	}
	return 0;
}

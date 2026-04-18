#include<bits/stdc++.h>
using namespace std;
int n,m,u,k;
int red()
{
    int x=0,w=1;
    char a=getchar();
    while(a<'0'||a>'9')
    {
        if(a==EOF)
            return -1;
        a=getchar();
    }
    while(a>='0'&&a<='9')
    {
        x=x*10+a-'0';
        a=getchar();
    }
    return x*w;
} 
int main()
{
	int sm,b;
	cin>>n>>k>>m;
	for(int i=1;i<=k;i++)
	{
		sm=0;
		int a,c;
		u=0;
		if((sm=red())==-1)
			sm=c;
        c=sm;
		while(sm--)
		{
			int a=0;
            if((a=red())==-1)
                a=b;
            b=a;
            u+=a;
		}
		cout<<u%(n+1)+1<<endl;
	}
	return 0;
}

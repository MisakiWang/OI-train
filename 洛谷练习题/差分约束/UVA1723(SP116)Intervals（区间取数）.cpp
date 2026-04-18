#include <bits/stdc++.h>
using namespace std;
struct bian
{
    int next, v, w;
} b[2000001];
int num,t,n, head[500020],dis[500020],maxn,minn=1e9,ans;
bool vis[500020];
void add(int u, int v, int w)
{
    b[++num].next = head[u];
    b[num].v = v;
    b[num].w = w;
    head[u] = num;
}
int spfa(int s)
{
    queue<int> q;
    q.push(s);
    vis[s]=1;
    dis[s]=0;
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        vis[u]=0;
        for(int i=head[u];i;i=b[i].next)
        {
            int v=b[i].v,w=b[i].w;
            if(dis[v]<dis[u]+w)
            {
                dis[v]=dis[u]+w;
                if(!vis[v])
                {
                    vis[v]=1;
                    q.push(v);
                }
            }
        }
    }
    return dis[maxn];
}
int main()
{
    scanf("%d",&t);
    while (t--)
    {
        minn=1e9,maxn=-1;
        memset(b, 0, sizeof(b));
        memset(head, 0, sizeof(head));
        memset(vis,0,sizeof(vis));
        scanf("%d",&n) ;
        for (int i = 1; i <= n; i++)
        {
            int u, v, w;
            scanf("%d%d%d",&u,&v,&w) ;
            add(u-1,v,w);
            maxn=max(maxn,v);
            minn=min(minn,u-1);
        }
        for(int i=minn;i<maxn;i++)
            add(i,i+1,0),add(i+1,i,-1);
        for(int i=minn;i<=maxn;i++)
            dis[i]=-1e8;
        ans=spfa(minn);
        if(t)
            printf("%d\n",ans);
        else
            printf("%d",ans);
    }
    return 0;
}
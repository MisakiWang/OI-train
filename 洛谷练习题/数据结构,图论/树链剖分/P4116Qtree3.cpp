#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N=1e5+5;
int n,q,num,cnt,id[N],top[N],dep[N],son[N],f[N],siz[N],head[N],in[N];

struct edge
{
    int nxt,v;
}e[N<<1];

void add(int u,int v)
{
    e[++num].nxt=head[u];
    e[num].v=v;
    head[u]=num;
}

struct TREE
{
    struct Tree
    {
        int l,r,minn;
    }t[N<<4];

    void pushup(int k)
    {
        t[k].minn=min(t[ls].minn,t[rs].minn);
    }

    void build(int l,int r,int k)
    {
        t[k].l=l,t[k].r=r,t[k].minn=1e9;
        if(l==r)
            return;
        int mid=(l+r)>>1;
        build(l,mid,ls);
        build(mid+1,r,rs);
    }

    void update(int o,int k)
    {
        if(t[k].l==o&&t[k].r==o)
        {
            if(t[k].minn==1e9)
                t[k].minn=o;
            else
                t[k].minn=1e9;
            return;
        }
        int mid=(t[k].l+t[k].r)>>1;
        if(o<=mid)
            update(o,ls);
        if(o>mid)
            update(o,rs);
        pushup(k);
    }

    int find(int l,int r,int k)
    {
        int ans=1e9;
        if(t[k].l>=l&&t[k].r<=r)
            return t[k].minn;
        int mid=(t[k].l+t[k].r)>>1;
        if(l<=mid)
            ans=min(ans,find(l,r,ls));
        if(r>mid)
            ans=min(ans,find(l,r,rs));
        return ans;
    }
}T;

void dfs1(int x,int fa,int deep)
{
    f[x]=fa,dep[x]=deep,siz[x]=1;
    int mson=-1;
    for(int i=head[x];i;i=e[i].nxt)
    {
        int v=e[i].v;
        if(v==fa)
            continue;
        dfs1(v,x,deep+1);
        siz[x]+=siz[v];
        if(siz[v]>mson)
            mson=siz[v],son[x]=v;
    }
}

void dfs2(int x,int topf)
{
    top[x]=topf,id[x]=++cnt,in[cnt]=x;
    if(!son[x])
        return;
    dfs2(son[x],topf);
    for(int i=head[x];i;i=e[i].nxt)
    {
        int v=e[i].v;
        if(v==f[x]||v==son[x])
            continue;
        dfs2(v,v);
    }
}

int query(int x,int y)
{
    int ans=1e9;
    while(top[x]!=top[y])
    {
        if(dep[top[x]]<dep[top[y]])
            swap(x,y);
        ans=min(ans,T.find(id[top[x]],id[x],1));
        x=f[top[x]];
    }
    if(dep[x]>dep[y])
        swap(x,y);
    ans=min(ans,T.find(id[x],id[y],1));
    return ans;
}

int main()
{
    scanf("%d%d",&n,&q);
    for(int i=1,u,v;i<n;i++)
    {
        scanf("%d%d",&u,&v);
        add(u,v),add(v,u);
    }
    dfs1(1,0,1),dfs2(1,1);
    T.build(1,n,1);
    while(q--)
    {
        int op,x;
        scanf("%d%d",&op,&x);
        if(op==0)
            T.update(id[x],1);
        else
        {
            int ans=query(1,x);
            if(ans==1e9)
                printf("-1\n");
            else
                printf("%d\n",in[ans]);
        }
    }
    return 0;
}
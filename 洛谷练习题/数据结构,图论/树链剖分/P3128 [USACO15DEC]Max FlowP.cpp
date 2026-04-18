#include<bits/stdc++.h>
#define ls (k<<1)
#define rs (k<<1|1)
using namespace std;

const int N = 100000;
int n, k, dep[N], siz[N], son[N], f[N], id[N], top[N], head[N], num, cnt;
struct edge
{
	int v,nxt;
} e[N<<1];

void add(int u, int v)
{
	e[++num].nxt = head[u];
	e[num].v = v;
	head[u] = num;
}

struct TREE
{
	struct Tree
	{
		int l, r, k, lz, maxn;
	} t[N<<4];
	
	void pushdown(int k)
	{
		t[ls].lz += t[k].lz, t[rs].lz += t[k].lz;
		t[ls].maxn += t[k].lz, t[rs].maxn += t[k].lz;
		t[k].lz = 0;
	}
		
	void pushup(int k)
	{
		t[k].maxn = max(t[ls].maxn, t[rs].maxn);
	}
	
	void build(int l, int r, int k)
	{
		t[k].l = l, t[k].r = r;
		if(l == r)
			return;
		int mid = (l + r) >> 1;
		build(l, mid, ls);
		build(mid + 1, r, rs);
	}
	
	void update(int l, int r, int k)
	{
		if(t[k].l >= l && t[k].r <= r)
		{
			t[k].lz++;
			t[k].maxn++;
			return;
		}
		pushdown(k);
		int mid = (t[k].l + t[k].r) >> 1;
		if(l <= mid)
			update(l, r, ls);
		if(r > mid)
			update(l, r, rs);
		pushup(k);
	}
}T;

void dfs1(int x, int fa, int deep)
{
	dep[x] = deep, f[x] = fa, siz[x] = 1;
	int mson = -1;
	for(int i = head[x]; i; i=e[i].nxt)
	{
		int v = e[i].v;
		if(v == fa)
			continue;
		dfs1(v, x, deep + 1);
		siz[x] += siz[v];
		if(siz[v] > mson)
			mson = siz[v], son[x] = v;
	}
}

void dfs2(int x, int topf)
{
	id[x] = ++cnt, top[x] = topf;
	if(!son[x])
		return;
	dfs2(son[x], topf);
	for(int i = head[x]; i; i = e[i].nxt)
	{
		int v = e[i].v;
		if(v == f[x] || v == son[x])
			continue;
		dfs2(v, v);
	}
}

void change(int x, int y)
{
	while(top[x] != top[y])
	{
		if(dep[top[x]] < dep[top[y]])
			swap(x, y);
		T.update(id[top[x]], id[x], 1);
		x = f[top[x]];
	}
	if(dep[x] > dep[y])
		swap(x, y);
	T.update(id[x], id[y], 1);
	return;
}

int main()
{
	scanf("%d%d", &n, &k);
	for(int i = 1, u, v; i < n; i++)
	{
		scanf("%d%d", &u, &v);
		add(u, v), add(v, u);
	}
	T.build(1, n, 1);
	dfs1(1, 0, 1), dfs2(1, 1);
	for(int i = 1, s, t;i <= k; i++)
	{
		scanf("%d%d", &s, &t);
		change(s, t);
	}
	return printf("%d", T.t[1].maxn), 0;
}

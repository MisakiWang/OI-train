#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 100000;
int dep[N], n, m, cnt, num, siz[N], son[N], f[N], id[N], top[N], head[N], ans;
struct edge
{
	int v, nxt;
} e[N << 1];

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
		int l, r, sum, lz;
	} t[N << 4];

	void pushdown(int k)
	{
		t[ls].lz += t[k].lz, t[rs].lz += t[k].lz;
		t[ls].sum += (t[ls].r - t[ls].l + 1) * t[k].lz;
		t[rs].sum += (t[rs].r - t[rs].l + 1) * t[k].lz;
		t[k].lz = 0;
	}

	void pushup(int k)
	{
		t[k].sum = t[ls].sum + t[rs].sum;
	}

	void build(int l, int r, int k)
	{
		t[k].l = l, t[k].r = r;
		if (l == r)
		{
			return;
		}
		int mid = (l + r) >> 1;
		build(l, mid, ls);
		build(mid + 1, r, rs);
		pushup(k);
	}

	void update(int l, int r, int k, int c)
	{
		if (t[k].l >= l && t[k].r <= r)
		{
			t[k].lz += c;
			t[k].sum += (t[k].r - t[k].l + 1) * c;
			return;
		}
		pushdown(k);
		int mid = (t[k].l + t[k].r) >> 1;
		if (l <= mid)
			update(l, r, ls, c);
		if (r > mid)
			update(l, r, rs, c);
		pushup(k);
	}

	int find(int c, int k)
	{
		int ans = 0;
		if (t[k].l == c && t[k].r == c)
			return t[k].sum;
		pushdown(k);
		int mid = (t[k].l + t[k].r) >> 1;
		if (c <= mid)
			ans += find(c, ls);
		if (c > mid)
			ans += find(c, rs);
		return ans;
		pushup(k);
	}
} T;

void dfs1(int x, int fa, int deep)
{
	dep[x] = deep, siz[x] = 1, f[x] = fa;
	int mson = -1;
	for (int i = head[x]; i; i = e[i].nxt)
	{
		int v = e[i].v;
		if (v == fa)
			continue;
		dfs1(v, x, deep + 1);
		siz[x] += siz[v];
		if (siz[v] > mson)
			mson = siz[v], son[x] = v;
	}
}

void dfs2(int x, int topf)
{
	top[x] = topf, id[x] = ++cnt;
	if (!son[x])
		return;
	dfs2(son[x], topf);
	for (int i = head[x]; i; i = e[i].nxt)
	{
		int v = e[i].v;
		if (v == f[x] || v == son[x])
			continue;
		dfs2(v, v);
	}
}

void change(int x, int y)
{
	while (top[x] != top[y])
	{
		if (dep[top[x]] < dep[top[y]])
			swap(x, y);
		T.update(id[top[x]], id[x], 1, 1);
		x = f[top[x]];
	}
	if (dep[x] > dep[y])
		swap(x, y);
	T.update(id[x] + 1, id[y], 1, 1);
}

int main()
{
	scanf("%d%d", &n, &m);
	for (int i = 1, u, v; i < n; i++)
	{
		scanf("%d%d", &u, &v);
		add(u, v), add(v, u);
	}
	dfs1(1, 0, 1), dfs2(1, 1);
	T.build(1, n, 1);
	char op;
	int x, y;
	while (m--)
	{
		cin >> op;
		scanf("%d%d", &x, &y);
		if (op == 'P')
			change(x, y);
		else
		{
			if (f[y] == x)
				swap(x, y);
			printf("%d\n", T.find(id[x], 1));
		}
	}
	return 0;
}

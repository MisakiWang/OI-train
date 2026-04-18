#include <bits/stdc++.h>
using namespace std;
int q[20000001], tot, h[60001], cnt[20001], f[20001];
bool vis[20001], flag;
struct bian
{
	int next, v, w;
} b[60001];
void add(int u, int v, int w)
{
	b[++tot].next = h[u];
	b[tot].v = v;
	b[tot].w = w;
	h[u] = tot;
}
void spfa()
{
	int n, m, u, v, w;
	tot = 0;
	memset(q, 0, sizeof(q));
	memset(vis, 0, sizeof(vis));
	memset(cnt, 0, sizeof(cnt));
	memset(h, 0, sizeof(h));
	memset(b, 0, sizeof(b));
	cin >> n >> m;
	fill(f + 1, f + n + 1, 1e9);
	for (int i = 1; i <= m; i++)
	{
		cin >> u >> v >> w;
		if (w >= 0)
			add(u, v, w), add(v, u, w);
		else
			add(u, v, w);
	}
	int head = 1, tail = 1;
	q[tail] = vis[1] = cnt[1] = 1;
	f[1] = 0;
	while (head <= tail)
	{
		u = q[head++];
		vis[u] = 0;
		for (int i = h[u]; i != 0; i = b[i].next)
		{
			v = b[i].v, w = b[i].w;
			if (f[v] > f[u] + w)
			{
				f[v] = f[u] + w;
				if (!vis[v])
				{
					if (++cnt[v] >= n)
					{
						cout << "YES" << endl;
						return;
					}
					q[++tail] = v;
					vis[v] = 1;
				}
			}
		}
	}
	cout << "NO" << endl;
	return;
}
int main()
{
	int t;
	cin >> t;
	while (t--)
		spfa();
	return 0;
}

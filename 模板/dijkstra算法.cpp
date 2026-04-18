#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int num, head[N], k, dis[N], tot, n, m;
bool vis[N];

struct edge
{
	int nxt, v, w;
} e[N << 1];

void add(int u, int v, int w)
{
	e[++num].nxt = head[u];
	e[num].v = v;
	e[num].w = w;
	head[u] = num;
}

struct Node
{
	int id, dis;
	bool operator<(const Node &cnt) const
	{
		return dis > cnt.dis;
	}
};
priority_queue<Node> q;

void dij(int s)
{
	for (int i = 1; i <= n; i++)
		dis[i] = 1e15, vis[i] = 0;
	Node x = {s, 0};
	dis[s] = 0;
	q.push(x);
	while (!q.empty())
	{
		Node now = q.top();
		q.pop();
		int u = now.id;
		if (vis[u])
			continue;
		vis[u] = 1;
		for (int i = head[u]; i; i = e[i].nxt)
		{
			int v = e[i].v, w = e[i].w;
			if (dis[v] > dis[u] + w)
			{
				dis[v] = dis[u] + w;
				Node nxt = {v, dis[v]};
				q.push(nxt);
			}
		}
	}
}
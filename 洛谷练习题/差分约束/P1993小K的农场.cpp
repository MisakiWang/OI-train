#include <bits/stdc++.h>
using namespace std;
int num, head[5001], dist[5001], tot[5001], n, m;
bool vis[5001];
struct way
{
    int next, v, w;
} b[10001];
void add(int u, int v, int w)
{
    b[++num].next = head[u];
    b[num].v = v;
    b[num].w = w;
    head[u] = num;
}
bool spfa(int s)
{
    memset(dist, 0x3f, sizeof(dist));
    queue<int> q;
    q.push(s);
    dist[s] = 0;
    vis[s] = 1;
    tot[s]++;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = b[i].next)
        {
            int v = b[i].v, w = b[i].w;
            if (dist[v] > dist[u] + w)
            {
                dist[v] = dist[u] + w;
                if (!vis[v])
                {
                    q.push(v), vis[v] = 1, tot[v]++;
                    if (tot[v] >= n)
                        return false;
                }
            }
        }
    }
    return true;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; i++)
    {
        int u, v, w, g;
        cin >> g;
        if (g == 1)
        {
            cin >> u >> v >> w;
            add(u, v, -w);
        }
        if (g == 2)
        {
            cin >> u >> v >> w;
            add(v, u, w);
        }
        if (g == 3)
        {
            cin >> u >> v;
            add(u, v, 0), add(v, u, 0);
        }
    }
    for (int i = 1; i <= n; i++)
        add(0, i, 0);
    if (!spfa(0))
        cout << "No";
    else
        cout << "Yes";
    return 0;
}
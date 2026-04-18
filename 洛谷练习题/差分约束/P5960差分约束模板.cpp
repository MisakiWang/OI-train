#include <bits/stdc++.h>
using namespace std;
const int N = 5001;
int num, n, m, head[5001], dis[5001], tot[5001];
bool vis[5001];
struct bian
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
bool spfa(int x)
{
    memset(dis, 63, sizeof(dis));
    queue<int> q;
    dis[x] = 0, vis[x] = 1;
    q.push(x);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = b[i].next)
        {
            int v = b[i].v, w = b[i].w;
            if (dis[u] + w < dis[v])
            {
                dis[v] = dis[u] + w;
                if (!vis[v])
                {
                    vis[v] = 1;
                    tot[v]++;
                    if (tot[v] >= n)
                        return false;
                    q.push(v);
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
        int u, v, w;
        cin >> v >> u >> w;
        add(u, v, w);
    }
    for (int i = 1; i <= n; i++)
        add(0, i, 0);
    if (!spfa(0))
        cout << "NO" << endl;
    else
        for (int i = 1; i <= n; i++)
            cout << dis[i] << " ";
    return 0;
}
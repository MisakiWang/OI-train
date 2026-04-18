#include <bits/stdc++.h>
using namespace std;
int head[2001], num, tot[101], dis[101], t, n, m;
bool vis[101];
struct bian
{
    int next, v, w;
} b[2001];
void add(int u, int v, int w)
{
    b[++num].next = head[u];
    b[num].v = v;
    b[num].w = w;
    head[u] = num;
}
bool spfa(int s)
{
    memset(dis, 63, sizeof(dis));
    memset(vis, 0, sizeof(vis));
    memset(tot, 0, sizeof(tot));
    queue<int> q;
    dis[s] = 0, vis[s] = 1, q.push(s);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = b[i].next)
        {
            int v = b[i].v, w = b[i].w;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                if (!vis[v])
                {
                    vis[v] = 1, tot[v]++;
                    q.push(v);
                    if (tot[v] >= n)
                        return true;
                }
            }
        }
    }
    return false;
}
int main()
{
    cin >> t;
    while (t--)
    {
        cin >> n >> m;
        // for (int i = 1; i <= n; i++)
        //     add(0, i, 0);
        memset(head, 0, sizeof(head));
        memset(b, 0, sizeof(b));
        num = 0;
        for (int i = 1; i <= m; i++)
        {
            int u, v, w;
            cin >> u >> v >> w;
            add(u - 1, v, w), add(v, u - 1, -w);
        }
        if (spfa(0))
            cout << "false" << endl;
        else
            cout << "trueP4447" << endl;
    }
}
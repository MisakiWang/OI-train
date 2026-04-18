#include <bits/stdc++.h>
using namespace std;
struct bian
{
    int next, v, w;
} b[10001];
int head[10001], num, dis[5001], tot[5001], n, m;
bool vis[5001];
void add(int u, int v, int w)
{
    b[++num].next = head[u];
    b[num].v = v;
    b[num].w = w;
    head[u] = num;
}
bool spfa(int s)
{
    queue<int> q;
    memset(dis, 0x3f, sizeof(dis));
    q.push(s);
    dis[s] = 0;
    vis[s] = 1;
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
                    vis[v] = 1;
                    tot[v]++;
                    if (tot[v] >= n)
                        return true;
                    q.push(v);
                }
            }
        }
    }
    return false;
}
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        add(0, i, 0);
    while (m--)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        add(v, u, w);
    }
    if (spfa(0))
    {
        cout << "NO SOLUTION";
        return 0;
    }
    int minn = 1e9;
    for (int i = 1; i <= n; i++)
        minn = min(minn, dis[i]);
    for (int i = 1; i <= n; i++)
        cout << dis[i] - minn << endl;
    return 0;
}
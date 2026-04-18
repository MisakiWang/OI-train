#include <bits/stdc++.h>
using namespace std;
struct bian
{
    int next, v, w;
} b[6001];
int head[6001], dis[4][3001], num, n, m;
bool vis[3001];
void add(int u, int v, int w)
{
    b[++num].next = head[u];
    b[num].v = v;
    b[num].w = w;
    head[u] = num;
}
typedef pair<int, int> p;
priority_queue<p, vector<p>, greater<p>> q;
void di(int s, int num)
{
    int tot = 0;
    memset(vis, 0, sizeof(vis));
    q.push(make_pair(0, s));
    dis[num][s] = 0;
    while (!q.empty() && tot < n)
    {
        int wu = q.top().first;
        int u = q.top().second;
        q.pop();
        if (vis[u])
            continue;
        tot++;
        vis[u] = 1;
        for (int i = head[u]; i; i = b[i].next)
        {
            int w = b[i].w, v = b[i].v;
            if (dis[num][v] > wu + w)
            {
                dis[num][v] = wu + w;
                q.push(make_pair(dis[num][v], v));
            }
        }
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; i++)
    {
        int u, v;
        cin >> u >> v;
        add(u, v, 1), add(v, u, 1);
    }
    memset(dis, 50, sizeof(dis));
    int s1, t1, s2, t2;
    cin >> s1 >> t1 >> s2 >> t2;
    di(1, 1), di(s1, 2), di(s2, 3);
    int ans = 1e7;
    for (int i = 1; i <= n; i++)
        if (dis[1][i] + dis[2][i] <= t1 && dis[1][i] + dis[3][i] <= t2)
            ans = min(ans, dis[1][i] + dis[2][i] + dis[3][i]);
    if (ans == 1e7)
        cout << -1;
    else
        cout << m - ans;
    return 0;
}
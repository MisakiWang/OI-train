#include <bits/stdc++.h>
using namespace std;

const int N = 1001;
const int inf = 1e9;
int n, m, ans, head[N], cur[N], num = 1, s, t, dep[N], num1, num2, maxn, ans1[N], ans2[N];
bool vis[N], used1[N], used2[N];
struct edge
{
    int v, nxt, w;
} e[N << 1];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

bool bfs()
{
    for (int i = 0; i <= n + 1 + m; i++)
        cur[i] = head[i], vis[i] = 0, dep[i] = 0;
    queue<int> q;
    vis[s] = 1, dep[s] = 1;
    q.push(s);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (w && !dep[v])
            {
                dep[v] = dep[u] + 1;
                if (!vis[v])
                    vis[v] = 1, q.push(v);
            }
        }
    }
    return dep[t];
}

int dfs(int u, int in)
{
    if (u == t)
        return in;
    int out = 0, res;
    for (int i = cur[u]; i && in; i = e[i].nxt)
    {
        cur[u] = i;
        int v = e[i].v, w = e[i].w;
        if (w && dep[v] == dep[u] + 1)
        {
            res = dfs(v, min(w, in));
            e[i].w -= res, e[i ^ 1].w += res;
            in -= res, out += res;
        }
    }
    if (out == 0)
        dep[u] = 0;
    return out;
}

int main()
{
    scanf("%d%d", &m, &n);
    s = 0, t = n + m + 1;
    for (int i = 1, w; i <= m; i++)
    {
        scanf("%d", &w);
        ans += w;
        add(s, i + n, w), add(i + n, s, 0);
        char tools[10000];
        memset(tools, 0, sizeof tools);
        cin.getline(tools, 10000);
        int ulen = 0, tool;
        while (sscanf(tools + ulen, "%d", &tool) == 1) //之前已经用scanf读完了赞助商同意支付该实验的费用
        {                                              //tool是该实验所需仪器的其中一个
            add(i + n, tool, inf), add(tool, i + n, 0);
            if (tool == 0)
                ulen++;
            else
            {
                while (tool)
                {
                    tool /= 10;
                    ulen++;
                }
            }
            ulen++;
        }
    }
    for (int i = 1, w; i <= n; i++)
    {
        scanf("%d", &w);
        add(i, t, w), add(t, i, 0);
    }
    while (bfs())
        maxn += dfs(s, 1e9);
    for (int i = 1; i <= m; i++)
        if (dep[i + n])
            printf("%d ", i);
    printf("\n");
    for (int i = 1; i <= n; i++)
        if (dep[i])
            printf("%d ", i);
    printf("\n");
    printf("%d", ans - maxn);
    return 0;
}
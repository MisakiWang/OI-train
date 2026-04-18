#include <bits/stdc++.h>
using namespace std;

const int M = 5e5 + 5;
vector<int> a[M], b[M];
int in[M], belong[M], dfn[M], dis[M], amax[M], ans[M], low[M], t, cnt, n, m, sum[M], maxn[M];
bool vis[M];
stack<int> s;
queue<int> q;

void tarjan(int x)
{
    low[x] = dfn[x] = ++t;
    s.push(x);
    vis[x] = true;
    for (int i = 0; i < a[x].size(); i++)
    {
        int v = a[x][i];
        if (!dfn[v])
            tarjan(v), low[x] = min(low[x], low[v]);
        else if (vis[v])
            low[x] = min(low[x], dfn[v]);
    }
    if (dfn[x] == low[x])
    {
        cnt++;
        int k = 0;
        while (k != x)
        {
            k = s.top();
            vis[k] = false;
            s.pop();
            belong[k] = cnt;
            maxn[cnt] = max(maxn[cnt], dis[k]);
            sum[cnt] += dis[k];
        }
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d", &dis[i]), belong[i] = i;
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        a[u].push_back(v);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < a[i].size(); j++)
        {
            int v = a[i][j];
            if (belong[i] != belong[v])
                b[belong[i]].push_back(belong[v]), in[belong[v]]++;
        }
    for (int i = 1; i <= cnt; i++)
        ans[i] = sum[i], amax[i] = maxn[i];
    for (int i = 1; i <= cnt; i++)
        if (!in[i])
            q.push(i);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = 0; i < b[u].size(); i++)
        {
            int v = b[u][i];
            in[v]--;
            if (!in[v])
                q.push(v);
            if (ans[v] < ans[u] + sum[v])
                ans[v] = ans[u] + sum[v], amax[v] = max(amax[u], maxn[v]);
            if (ans[v] == ans[u] + sum[v])
                amax[v] = max(amax[u], amax[v]);
        }
    }
    int p = 1;
    for (int i = 2; i <= cnt; i++)
        if (ans[i] > ans[p] || (ans[i] == ans[p] && amax[i] > amax[p]))
            p = i;
    printf("%d %d", ans[p], amax[p]);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;

const int N = 590001;
int head[N], n, m, num, ans[N], tot, in[N], dis_u, temp, dis_v, cnt, res[N], flag, tmp;
bool vis[N], used[N];
vector<int> e[N];

struct edge
{
    int u, v;
} te[N];

void dfs1(int x)
{
    printf("%d ", x);
    vis[x] = 1;
    for (int i = 0; i < e[x].size(); i++)
    {
        int v = e[x][i];
        if (!vis[v])
            dfs1(v);
    }
}

void dfs2(int x)
{
    ans[++cnt] = x;
    vis[x] = 1;
    if (!used[x])
    {
        int flag = 0;
        for (int i = 0; i < e[x].size(); i++)
        {
            if (temp)
                break;
            int v = e[x][i];
            if (vis[v])
                continue;
            if (!used[v])
            {
                i++;
                while (vis[e[i][0]] && i < e[x].size())
                    i++;
                if (i != e[x].size())
                    tmp = e[x][i];
                else if (v > tmp)
                {
                    flag = 1;
                    temp = 1;
                }
                break;
            }
        }
        for (int i = 0; i < e[x].size(); i++)
        {
            int v = e[x][i];
            if (vis[v])
                continue;
            if (!used[v] && flag)
                continue;
            dfs2(v);
        }
    }
    else
    {
        for (int i = 0; i < e[x].size(); i++)
        {
            int v = e[x][i];
            if (vis[v])
                continue;
            dfs2(v);
        }
    }
}

void topu()
{
    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (in[i] == 1)
            q.push(i), used[i] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        used[u] = true;
        for (int i = 0; i < e[u].size(); i++)
        {
            int v = e[u][i];
            in[v]--;
            if (in[v] == 1)
                q.push(v), used[v] = true;
        }
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
        e[v].push_back(u);
        te[i].u = u, te[i].v = v;
        in[u]++, in[v]++;
    }
    for (int i = 1; i <= n; i++)
        sort(e[i].begin(), e[i].end());
    if (m == n - 1)
        dfs1(1);
    else
    {
        topu();
        flag = 0;
        tmp = 0x3f3f3f3f;
        dfs2(1);
        for (int i = 1; i <= n; i++)
            printf("%d ", ans[i]);
    }
    return 0;
}
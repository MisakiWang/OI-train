#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1000001;
const int M = 5000001;
int n, m, head[N], dfn[N], low[N], cnt[N], num, ans[N], tim, cut[N];

struct edge
{
    int u, v, nxt;
} e[M];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

void tarjan(int u)
{
    dfn[u] = low[u] = ++tim;
    cnt[u] = 1;
    int flag = 0, sum = 0;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v);
            cnt[u] += cnt[v];
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u])
            {
                ans[u] += (long long)cnt[v] * (n - cnt[v]);
                sum += cnt[v];
                flag++;
                if (u != 1 || flag > 1)
                    cut[u] = true;
            }
        }
        else
            low[u] = min(low[u], dfn[v]);
    }
    if (!cut[u])
        ans[u] = 2 * (n - 1);
    else
        ans[u] += (long long)(n - sum - 1) * (sum + 1) + (n - 1);
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%lld%lld", &u, &v);
        add(u, v), add(v, u);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
        printf("%lld\n", ans[i]);
    return 0;
}
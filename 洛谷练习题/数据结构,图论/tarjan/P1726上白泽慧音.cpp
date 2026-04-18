#include <bits/stdc++.h>
using namespace std;

const int N = 5001;
const int M = 50001;
int n, m, tot, num, cnt[N], dfn[N], low[N], head[N], tim, ans[N];
bool vis[N];
stack<int> s;
vector<int> scc[N];

struct edge
{
    int u, v, nxt;
} e[M << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].u = u;
    e[num].v = v;
    head[u] = num;
}

void tarjan(int x)
{
    low[x] = dfn[x] = ++tim;
    s.push(x);
    vis[x] = 1;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v);
            low[x] = min(low[x], low[v]);
        }
        else if (vis[v])
            low[x] = min(low[x], dfn[v]);
    }
    if (low[x] == dfn[x])
    {
        int k;
        tot++;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            cnt[tot]++;
            scc[tot].push_back(k);
        } while (k != x);
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v, a; i <= m; i++)
    {
        scanf("%d%d%d", &u, &v, &a);
        if (a == 1)
            add(u, v);
        if (a == 2)
            add(u, v), add(v, u);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    int maxn = 0, id;
    for (int i = 1; i <= tot; i++)
    {
        if (cnt[i] > maxn)
            maxn = cnt[i], id = i;
    }
    printf("%d\n", maxn);
    num = 0;
    for (int i = 0; i < scc[id].size(); i++)
        ans[++num] = scc[id][i];
    sort(ans + 1, ans + 1 + num);
    for (int i = 1; i <= num; i++)
        printf("%d ", ans[i]);
    return 0;
}
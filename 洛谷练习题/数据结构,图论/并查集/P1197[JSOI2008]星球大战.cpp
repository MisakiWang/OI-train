#include <bits/stdc++.h>
using namespace std;

const int N = 400001;
int f[N << 1], head[N << 1], p[N << 1], ans[N << 1], n, m, num, k, x, tot;
bool vis1[N << 1];

struct edge
{
    int v, next, u;
} e[N];

void add(int u, int v)
{
    e[++num].next = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

int find(int x) { return f[x] == x ? x : f[x] = find(f[x]); }

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; i++)
        f[i] = i;
    for (int i = 1; i <= m; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    scanf("%d", &k);
    for (int i = 1; i <= k; i++)
        scanf("%d", &p[i]), vis1[p[i]] = 1;
    tot = n - k;
    for (int i = 1; i <= num; i++)
    {
        int u = e[i].u, v = e[i].v, xx = find(u), yy = find(v);
        if (!vis1[u] && !vis1[v] && xx != yy)
            tot--, f[xx] = yy;
    }
    ans[k + 1] = tot;
    for (int i = k; i >= 1; i--)
    {
        tot++;
        vis1[p[i]] = 0;
        for (int j = head[p[i]]; j; j = e[j].next)
        {
            int v = e[j].v, xx = find(p[i]), yy = find(v);
            if (!vis1[v] && xx != yy)
                tot--, f[xx] = yy;
        }
        ans[i] = tot;
    }
    for (int i = 1; i <= k + 1; i++)
        printf("%d\n", ans[i]);
    return 0;
}
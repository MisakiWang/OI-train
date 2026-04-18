#include <bits/stdc++.h>
using namespace std;

const int N = 100001;
int head[N], num, r[N], n, m, ans, dep[N], t[N], k;
struct edge
{
    int v, nxt;
} e[N << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

void tp()
{
    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (!r[i])
            q.push(i), t[++k] = i;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v;
            r[v]--;
            if (!r[v])
                q.push(v), t[++k] = v;
        }
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v);
        r[v]++;
    }
    tp();
    for (int i = 1; i <= n; i++)
        dep[i] = 1;
    for (int i = 1; i <= n; i++)
    {
        int u = t[i];
        for (int j = head[u]; j; j = e[j].nxt)
        {
            int v = e[j].v;
            dep[v] = max(dep[v], dep[u] + 1);
        }
    }
    for (int i = 1; i <= n; i++)
        printf("%d\n", dep[i]);
    return 0;
}
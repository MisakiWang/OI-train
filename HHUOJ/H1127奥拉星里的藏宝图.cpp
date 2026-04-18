#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
const int Mod = 1e9 + 7;
int head[N], num, n, m, k, v[N], s, t, f[N][100];
bool vis[N];
queue<int> q;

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

int main()
{
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= n; i++)
        scanf("%d", &v[i]);
    scanf("%d%d", &s, &t);
    for (int i = 1, a, b; i <= m; i++)
    {
        scanf("%d%d", &a, &b);
        add(a, b);
    }
    f[s][v[s] % k] = 1;
    q.push(s);
    vis[s] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int vv = e[i].v;
            for (int j = 0; j < k; j++)
                if (f[u][j])
                    f[vv][(j + v[vv]) % k] = (f[vv][(j + v[vv]) % k] + f[u][j]) % Mod;
            if (!vis[vv])
                q.push(vv), vis[vv] = 1;
        }
    }
    printf("%d", f[t][0]);
    return 0;
}
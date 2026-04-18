#include <bits/stdc++.h>
#define ll __int128
using namespace std;
const int N = 1e5 + 5;
struct edge
{
    int next, v;
} e[500500];
struct dist
{
    ll p, q;
} dis[N];
int r[N], c[N], n, m, head[N], num;
bool vis[N];
void add(int u, int v)
{
    e[++num].next = head[u];
    e[num].v = v;
    head[u] = num;
}
void yue(int f)
{
    ll a = dis[f].p, b = dis[f].q;
    while (a % b != 0)
    {
        ll x = a % b;
        a = b;
        b = x;
    }
    dis[f].p = dis[f].p / b;
    dis[f].q = dis[f].q / b;
}
void plu(int u, int v)
{
    if (!dis[v].p && !dis[v].q)
        dis[v].p = dis[u].p, dis[v].q = dis[u].q;
    else
    {
        dis[v].p = dis[u].p * dis[v].q + dis[v].p * dis[u].q;
        dis[v].q = dis[v].q * dis[u].q;
    }
    yue(v);
}
void topu()
{
    queue<int> qu;
    for (register int i = 1; i <= m; i++)
    {
        dis[i].p = dis[i].q = 1;
        qu.push(i);
        vis[i] = 1;
    }
    while (!qu.empty())
    {
        int u = qu.front();
        qu.pop();
        vis[u] = 1;
        if (dis[u].p % c[u] == 0)
            dis[u].p /= c[u];
        else
            dis[u].q *= c[u];
        for (int i = head[u]; i; i = e[i].next)
        {
            int v = e[i].v;
            plu(u, v);
            r[v]--;
            if (!r[v] && !vis[v] && c[v])
            {
                qu.push(v);
                vis[v] = 1;
            }
        }
    }
}
void print(ll n)
{
    if (n > 9)
        print(n / 10);
    putchar(n % 10 + 48);
}
int main()
{
    // freopen("water.in","r",stdin);
    // freopen("water.out","w",stdout);
    scanf("%d%d", &n, &m);
    for (register int i = 1; i <= n; i++)
    {
        int di, v;
        scanf("%d", &di);
        c[i] = di;
        while (di--)
        {
            scanf("%d", &v);
            add(i, v);
            r[v]++;
        }
    }
    topu();
    for (int i = 1; i <= n; i++)
        if (!c[i])
            print(dis[i].p), putchar(' '), print(dis[i].q), putchar('\n');
    return 0;
}
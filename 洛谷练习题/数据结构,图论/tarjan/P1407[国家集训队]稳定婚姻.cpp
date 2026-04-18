#include <bits/stdc++.h>
using namespace std;

const int N = 10001;
const int M = 200001;
int n, m, head[N], tot, belong[N], num, low[N], dfn[N], tim;
bool vis[N];
map<string, int> f;
string girl, boy;
stack<int> s;

int min(int x, int y) { return x < y ? x : y; }

struct edge
{
    int v, nxt;
} e[M << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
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
    if (dfn[x] == low[x])
    {
        tot++;
        int k;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
        } while (k != x);
    }
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        cin >> girl >> boy;
        f[girl] = i, f[boy] = n + i;
        add(f[girl], f[boy]);
    }
    scanf("%d", &m);
    for (int i = 1; i <= m; i++)
    {
        cin >> girl >> boy;
        add(f[boy], f[girl]);
    }
    for (int i = 1; i <= n * 2; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
    {
        if (belong[i] == belong[i + n])
            printf("Unsafe\n");
        else
            printf("Safe\n");
    }
    return 0;
}
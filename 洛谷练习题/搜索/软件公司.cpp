#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int n, head[N], num, ans[N], tot;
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

void dfs(int x)
{
    priority_queue<int, vector<int>, greater<int>> q;
    ans[++tot] = x;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        q.push(v);
    }
    while (!q.empty())
    {
        dfs(q.top());
        q.pop();
    }
}

int main()
{
    scanf("%d", &n);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v);
    }
    dfs(1);
    for (int i = 1; i <= n; i++)
        printf("%d ", ans[i]);
    return 0;
}
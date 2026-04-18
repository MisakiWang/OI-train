#include <bits/stdc++.h>
using namespace std;

int n, mat[8001][2], head[8001], num, s1, s2, ans;
bool vis[8001];
struct edge
{
    int v, next;
} e[100001];

void add(int u, int v)
{
    e[++num].next = head[u];
    e[num].v = v;
    head[u] = num;
}

bool find(int x)
{
    for (int i = head[x]; i; i = e[i].next)
    {
        int v = e[i].v;
        if (vis[v])
            continue;
        vis[v] = 1;
        if (!mat[v][0] || find(mat[v][0]))
        {
            mat[v][0] = x;
            return true;
        }
        if (!mat[v][1] || find(mat[v][1]))
        {
            mat[v][1] = x;
            return true;
        }
    }
    return false;
}

int match()
{
    for (int i = 1; i <= 2 * n; i++)
    {
        memset(vis, 0, sizeof(vis));
        if (find(i))
            ans++;
    }
    return ans;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= 2 * n; i++)
    {
        scanf("%d%d", &s1, &s2);
        add(i, s1), add(i, s2);
    }
    printf("%d", match());
    return 0;
}
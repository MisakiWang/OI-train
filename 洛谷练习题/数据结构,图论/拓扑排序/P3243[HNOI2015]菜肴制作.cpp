#include <bits/stdc++.h>
using namespace std;

const int N = 100001;
int T, n, m, head[N], num, r[N];
vector<int> ans;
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
    ans.clear();
    priority_queue<int> q;
    for (int i = 1; i <= n; i++)
        if (!r[i])
            q.push(i);
    while (!q.empty())
    {
        int u = q.top();
        ans.push_back(u);
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v;
            r[v]--;
            if (!r[v])
                q.push(v);
        }
    }
}

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        bool f = 0;
        num = 0;
        memset(head, 0, sizeof(head));
        memset(e, 0, sizeof(e));
        memset(r, 0, sizeof(r));
        scanf("%d%d", &n, &m);
        for (int i = 1, u, v; i <= m; i++)
        {
            scanf("%d%d", &u, &v);
            add(v, u);
            r[u]++;
            if (u == v)
                f = 1;
        }
        if (f)
        {
            printf("Impossible!\n");
            continue;
        }
        tp();
        f = 0;
        for (int i = 1; i <= n; i++)
            if (r[i])
            {
                f = 1;
                break;
            }
        if (f)
        {
            printf("Impossible!\n");
            continue;
        }
        for (int i = n - 1; i >= 0; i--)
            printf("%d ", ans[i]);
        cout << endl;
    }
}
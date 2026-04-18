#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 10;
int pre[N], n, maxx, cnt, ans[N], aft[N];

struct nn
{
    int l, r, id;
} c[N];

bool cmp(nn a, nn b)
{
    return a.l < b.l;
}

int main()
{
    cin >> n;
    for (int i = 1, x, y; i <= n; i++)
    {
        cin >> x >> y;
        c[i] = (nn){x, y, i};
        pre[x]++, pre[y + 1]--;
        maxx = max(maxx, y);
    }
    int a = 0;
    for (int i = 1; i <= maxx; i++)
    {
        a += pre[i];
        cnt = max(cnt, a);
    }
    printf("%d\n", cnt);
    sort(c + 1, c + 1 + n, cmp);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= cnt; j++)
            if (aft[j] < c[i].l)
            {
                aft[j] = c[i].r, ans[c[i].id] = j;
                break;
            }
    for (int i = 1; i <= n; i++)
        printf("%d\n", ans[i]);
    return 0;
}
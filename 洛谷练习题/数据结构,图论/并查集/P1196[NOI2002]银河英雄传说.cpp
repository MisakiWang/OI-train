#include <bits/stdc++.h>
using namespace std;
const int N = 30001;
int pre[N], f[N], tot[N];
char a;
int find(int x)
{
    if (f[x] == x)
        return x;
    int fa = find(f[x]);
    pre[x] += pre[f[x]];
    return f[x] = fa;
}

int main()
{
    int t, x, y;
    scanf("%d", &t);
    for (int i = 1; i < N; i++)
        f[i] = i, pre[i] = 0, tot[i] = 1;
    while (t--)
    {
        cin >> a;
        scanf("%d%d", &x, &y);
        int xx = find(x), yy = find(y);
        if (a == 'M')
        {
            f[xx] = yy;
            pre[xx] = tot[yy];
            tot[yy] += tot[xx];
            tot[xx] = 0;
        }
        if (a == 'C')
        {
            if (xx != yy)
                cout << -1 << endl;
            else
                printf("%d\n", abs(pre[x] - pre[y]) - 1);
        }
    }
    return 0;
}
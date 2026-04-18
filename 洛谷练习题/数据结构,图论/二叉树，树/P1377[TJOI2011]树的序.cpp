#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, a[N], s[N], ls[N], rs[N], top, pos;

void print(int x)
{
    if (!x)
        return;
    printf("%d ", x);
    print(ls[x]), print(rs[x]);
}

int main()
{
    scanf("%d", &n);
    for (int i = 1, x; i <= n; i++)
        scanf("%d", &x), a[x] = i;
    for (int i = 1; i <= n; i++)
    {
        pos = top;
        while (pos > 1 && a[s[pos]] > a[i])
            pos--;
        if (pos)
            rs[s[pos]] = i;
        if (pos < top)
            ls[i] = s[pos + 1];
        s[++pos] = i;
        top = pos;
    }
    print(s[1]);
    return 0;
}
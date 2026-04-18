#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int T, n;
string s;
int c[N];

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        bool fg = 0;
        int cnt = 0;
        scanf("%d", &n);
        cin >> s;
        char o = s[0];
        int l = 1;
        for (int i = 1; i < n; i++)
        {
            if (s[i] != o)
            {
                c[++cnt] = l;
                if (c[cnt] >= 2)
                    fg = 1;
                l = 1, o = s[i];
            }
            else
                l++;
        }
        if (l >= 2)
            fg = 1;
        c[++cnt] = l;
        if (!fg)
        {
            printf("0\n");
            continue;
        }
        int ll = n, rr = n, maxx, minn;
        for (int i = 1; i <= cnt; i++)
            if (c[i] >= 2)
            {
                ll = i - 1;
                break;
            }
        for (int i = cnt; i >= 1; i--)
            if (c[i] >= 2)
            {
                rr = cnt - i;
                break;
            }
        maxx = max(cnt - min(ll, rr), cnt / 2 + 1);
        ll = 0, rr = 0;
        for (int i = 1; i <= cnt / 2 + 1; i++)
            if (c[i] >= 2)
                ll = i - 1;
        for (int i = cnt; i >= cnt / 2 + 1; i--)
            if (c[i] >= 2)
                rr = cnt - i;
        minn = max(cnt / 2 + 1, cnt - ll - rr);
        printf("%d\n", maxx - minn);
    }
}
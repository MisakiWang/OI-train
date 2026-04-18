#include <bits/stdc++.h>
using namespace std;

const int N = 1e7 + 7;
int T, n, k, l, cnt0, ans[N];
char a[N];

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        cnt0 = l = 0;
        scanf("%d%d", &n, &k);
        scanf("%s", a);
        for (int i = 0; i < n; i++)
        {
            if (a[i] == '0')
                cnt0++;
        }
        bool fg = 0;
        for (int i = 0; i < cnt0; i++)
        {
            if (a[i] == '1')
                ans[++l] = i + 1;
            if (l * 2 > k)
            {
                fg = 1;
                printf("N0\n");
                break;
            }
        }
        if (fg)
            continue;
        fg = 0;
        for (int i = cnt0; i < n; i++)
        {
            if (a[i] == '0')
                ans[++l] = i + 1;
            if (l > k)
            {
                fg = 1;
                printf("N0\n");
                break;
            }
        }
        if (fg)
            continue;
        printf("YE5\n");
        printf("%d ", l);
        for (int i = 1; i <= l; i++)
            printf("%d ", ans[i]);
        printf("\n");
    }
    return 0;
}
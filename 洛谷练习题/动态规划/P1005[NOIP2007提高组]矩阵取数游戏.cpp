#include <bits/stdc++.h>
#define k m - (R - L)
#define lint __int128
using namespace std;

int n, m, num[101];
lint ans, p[101], f[101][101];

inline int read()
{
    int X = 0, w = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9')
    {
        if (ch == '-')
            w = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9')
        X = (X << 3) + (X << 1) + ch - '0', ch = getchar();
    return X * w;
}

lint dp(int L, int R)
{
    if (f[L][R] != -1)
        return f[L][R];
    if (R - L >= 1)
        f[L][R] = max(num[L] * p[k] + dp(L + 1, R), dp(L, R - 1) + num[R] * p[k]);
    else
        f[L][R] = num[L] * p[k];
    return f[L][R];
}

void print(lint x)
{
    if (!x)
        return;
    if (x)
        print(x / 10);
    putchar(x % 10 + '0');
}

int main()
{
    n = read();
    m = read();
    p[0] = 1;
    for (int i = 1; i <= m; i++)
        p[i] = p[i - 1] * 2;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
            num[j] = read();
        memset(f, -1, sizeof(f));
        ans += dp(1, m);
    }
    if (!ans)
        printf("0");
    else
        print(ans);
    return 0;
}
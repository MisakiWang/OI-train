#include <bits/stdc++.h>
using namespace std;

const int Maxn = 500;
int N, M, K, X;
char S[Maxn + 5];
char s[Maxn + 5][30];
char ans[Maxn + 5];

inline int read()
{
    int x = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9')
    {
        if (ch == '-')
            f = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9')
    {
        x = (x << 1) + (x << 3) + (ch ^ 48);
        ch = getchar();
    }
    return f * x;
}

int main()
{
    N = read(), M = read(), K = read(), X = read();
    scanf("%s", S);
    for (register int i = 1; i <= M; i++)
    {
        scanf("%s", s[i]);
        sort(s[i], s[i] + K);
    }
    for (register int i = M; i >= 1; i--)
    {
        int t = (X - 1) % K;
        ans[i] = s[i][t];
        if (X % K == 0)
            X /= K;
        else
            X = X / K + 1;
    }
    for (register int i = 0, j = 1; i < N; i++)
    {
        if (S[i] == '#')
        {
            putchar(ans[j]);
            j++;
        }
        else
            putchar(S[i]);
    }
    return 0;
}
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 19260817;
int x, y, a, b;

inline int read()
{
    int X = 0, w = 0;
    char ch = 0;
    while (!isdigit(ch))
        w |= ch == '-', ch = getchar();
    while (isdigit(ch))
        X = ((X << 3) + (X << 1) + (ch ^ 48)) % mod, ch = getchar();
    return w ? -X : X;
}

void exgcd(int a, int b, int &x, int &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return;
    }
    exgcd(b, a % b, y, x);
    y -= a / b * x;
}

signed main()
{
    a = read(), b = read();
    if (b == 0)
        return printf("Angry!"), 0;
    exgcd(b, mod, x, y);
    printf("%lld", a * ((x + mod) % mod) % mod);
    return 0;
}
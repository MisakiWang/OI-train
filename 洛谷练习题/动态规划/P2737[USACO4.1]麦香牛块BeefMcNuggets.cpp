#include <bits/stdc++.h>
using namespace std;

int n, a[11], minn = 1e9, flag, ans;
bool f[80000];

int gcd(int a, int b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int lcm(int a, int b) { return a * b / gcd(a, b); }

int main()
{
    scanf("%d", &n);
    if (n == 1)
    {
        cout << 0;
        return 0;
    }
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    flag = a[1];
    for (int i = 2; i <= n; i++)
    {
        flag = gcd(a[i], flag);
        if (flag == 1)
            break;
    }
    if (flag != 1)
    {
        cout << 0;
        return 0;
    }
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
        {
            int t = lcm(a[i], a[j]);
            if (minn > t && gcd(a[i], a[j]) == 1)
                minn = t;
        }
    f[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < minn; j++)
            if (f[j])
                f[j + a[i]] = 1;
    for (int i = 0; i <= minn; i++)
        if (!f[i])
            ans = i;
    printf("%d", ans);
    return 0;
}
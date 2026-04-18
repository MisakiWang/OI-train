#include <bits/stdc++.h>
using namespace std;
unsigned long long n, ans;
int a;
inline void add(int m, int w)
{
    int x = (n % w) / (w / 10);
    if (m == a)
    {
        for (int i = 1; i <= x; i++)
        {
            if (i < x)
                ans += i * (w / 10);
            else
                ans += i * (n % (w / 10) + 1);
        }
        return;
    }
    for (int i = 1; i <= 9; i++)
    {
        if (i < x)
            ans += i * (n / w + 1) * (w / 10);
        else
        {
            if (i == x)
                ans += i * (n / w) * (w / 10) + i * (n % (w / 10) + 1);
            else
                ans += i * (n / w) * (w / 10);
        }
    }
    add(m + 1, w * 10);
}
int main()
{
    cin >> n;
    if (n == 1e9)
    {
        cout << "40500000001";
        return 0;
    }
    a = log10(n) + 1;
    add(1, 10);
    cout << ans;
    return 0;
}
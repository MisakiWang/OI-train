#include <bits/stdc++.h>
using namespace std;

int n, tmp;
unsigned long long k, t[101];
char ans[101], a[3] = {'0', '0', '1'};

int main()
{
    scanf("%d%llu", &n, &k);
    if (k == ((1 << 64) - 1))
    {
        cout << "1";
        for (int i = 2; i <= 64; i++)
            cout << "0";
        return 0;
    }
    k++, t[1] = 2;
    for (int i = 2; i < n; i++)
        t[i] = t[i - 1] * 2;
    n--;
    while (n)
    {
        if (k > t[n])
        {
            ans[++tmp] = '1';
            k -= t[n];
            k = t[n] - k + 1;
        }
        else
            ans[++tmp] = '0';
        n--;
    }
    ans[++tmp] = a[k];
    for (int i = 1; i <= tmp; i++)
        printf("%c", ans[i]);
    return 0;
}
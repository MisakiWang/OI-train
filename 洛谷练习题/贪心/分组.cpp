#include <bits/stdc++.h>
using namespace std;
int a[100001], len[100001], b[100001], cnt, n, minn = 1e9;
int main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    sort(a + 1, a + 1 + n);
    for (int i = 1; i <= n; i++)
    {
        bool f = 0;
        int res = 0, maxn = 1e9;
        for (int j = 1; j <= cnt; j++)
        {
            if (len[j] < maxn && b[j] == a[i] - 1)
            {
                res = j, maxn = len[j];
                f = 1;
            }
        }
        if (f)
        {
            b[res] = a[i];
            len[res]++;
        }
        else
        {
            b[++cnt] = a[i];
            len[cnt] = 1;
        }
    }
    for (int i = 1; i <= cnt; i++)
        minn = min(minn, len[i]);
    cout << minn;
    return 0;
}
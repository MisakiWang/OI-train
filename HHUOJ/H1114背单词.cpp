#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, k, a[N], minn = 0;

bool check(int m)
{
    int cnt = 1, sum = 0;
    for (int i = 1; i <= n; i++)
    {
        if (sum + a[i] > m)
            sum = a[i], cnt++;
        else
            sum += a[i];
    }
    if (cnt > k)
        return true;
    else
        return false;
}

int main()
{
    scanf("%d%d", &n, &k);
    for (int i = 1, o; i <= n; i++)
    {
        scanf("%d", &o);
        a[i] = o * o;
        minn = max(minn, a[i]);
    }
    int l = minn, r = 1e8 + 9, mid;
    while (l <= r)
    {
        mid = (l + r) >> 1;
        // cout << mid << " ";
        if (check(mid))
            l = mid + 1;
        else
            r = mid - 1;
    }
    printf("%d", l);
}
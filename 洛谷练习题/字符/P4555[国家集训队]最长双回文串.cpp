#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
string s;
char a[N << 1];
int ans, p[N << 1], r[N], l[N], num, mid, rt;

signed main()
{
    cin >> s;
    int len = s.length();
    a[0] = '!';
    for (int i = 0; i < len; i++)
        a[++num] = '#', a[++num] = s[i];
    a[++num] = '#';
    for (int i = 1; i <= num; i++)
    {
        if (i <= rt)
            p[i] = min(p[mid * 2 - i], rt - i + 1);
        else
            p[i] = 1;
        while (a[i - p[i]] == a[i + p[i]])
            p[i]++;
        if (i + p[i] > rt)
            rt = i + p[i] - 1, mid = i;
    }
    for (int i = 1; i <= num; i++)
    {
        while (p[i] >= 1)
        {
            if (l[(i - p[i] + 2) >> 1] > p[i] - 1 && r[(i + p[i] - 2) >> 1] > p[i] - 1)
                break;
            l[(i - p[i] + 2) >> 1] = max(l[(i - p[i] + 2) >> 1], p[i] - 1);
            if (r[(i + p[i] - 2) >> 1] > p[i] - 1)
                break;
            r[(i + p[i] - 2) >> 1] = max(p[i] - 1, r[(i + p[i] - 2) >> 1]);
            p[i] -= 2;
        }
    }
    for (int i = 2; i <= len; i++)
        ans = max(ans, r[i - 1] + l[i]);
    printf("%lld", ans);
    return 0;
}
#include <bits/stdc++.h>
using namespace std;

const int N = 5e7 + 7;
char a[N << 1];
int p[N], mid, r, tot, ans;
string s;

int main()
{
    cin >> s;
    int l = s.length();
    a[0] = '!';
    for (int i = 0; i < l; i++)
        a[++tot] = '#', a[++tot] = s[i];
    a[++tot] = '#';
    for (int i = 1; i <= tot; i++)
    {
        if (i <= r)
            p[i] = min(p[mid * 2 - i], r - i + 1);
        while (a[i + p[i]] == a[i - p[i]])
            p[i]++;
        if(p[i]+i-1>=r)
            r = p[i] + i - 1, mid = i;
        ans = max(ans, p[i]);
    }
    return printf("%d", ans - 1), 0;
}
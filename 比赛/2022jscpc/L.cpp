#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
string s;
int a[N], b[N], ans, cnt;

int main()
{
    cin >> s;
    int ll = s.length();
    for (int i = 0; i < ll; i++)
    {
        if (s[i] == 'B')
        {
            int l = i - 1, r = i + 1;
            while (l >= 0 && s[l] == 'A')
                l--;
            while (r < ll && s[r] == 'C')
                r++;
            a[i] = min(i - l, r - i) - 1;
            b[i] = (i + 1) % 2;
            i = r;
        }
    }
    for (int i = 0; i < ll; i++)
    {
        if (s[i] != 'B' || a[i] == 0)
            continue;
        if (cnt == 0)
        {
            if (b[i] == 1)
                cnt++, ans++;
            else
            {
                if (a[i] == 1)
                    ans++;
                if (a[i] > 1)
                    ans += 2, cnt++;
            }
        }
        else
            ans += min(a[i], cnt + (b[i] == 0) + 1), cnt++;
    }
    printf("%d", ans);
}
// BBAABCAAABCCC
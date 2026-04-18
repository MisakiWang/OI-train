#include <bits/stdc++.h>
using namespace std;

const int N = 1 << 17 + 1;
int T, n;
bool f[N][20];
string s;

void sovle()
{
    int num = 0;
    scanf("%d", &n);
    for (int i = 0; i <= (1 << n) - 1; i++)
        for (int j = 0; j <= n; j++)
            f[i][j] = 0;
    map<string, int> mp;
    int a[101], b[101];
    string s[20], ss[20];
    for (int i = 1; i <= n; i++)
    {
        cin >> s[i] >> ss[i];
        if (!mp[s[i]])
            mp[s[i]] = ++num;
        if (!mp[ss[i]])
            mp[ss[i]] = ++num;
        a[i]=mp[s[i]];
        b[i] = mp[ss[i]];
    }
    for (int i = 0; i < n; i++)
        f[1 << i][i + 1] = 1;
    // if (mp[s[1]] == mp[s[2]])
    for (int i = 1; i <= (1 << n) - 1; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (!f[i][j + 1])
                continue;
            for (int k = 0; k < n; k++)
            {
                if (i >> k & 1)
                    continue;

                if (a[k+1] ==a[j+1] ||b[k+1] == b[j+1])
                    f[i | (1 << k)][k + 1] = 1;
            }
        }
    }
    // cout << f[2][2] << " " << f[3][1] << endl;
    int ans = 1e9;
    for (int i = 1; i <= (1 << n) - 1; i++)
    {
        int o = 0;
        for (int k = 0; k < n; k++)
            if ((i >> k) & 1)
                o++;
        for (int j = 0; j < n; j++)
        {
            if (f[i][j + 1])
                ans = min(ans, n - o);
        }
    }
    printf("%d\n", ans);
}
/*
1 4
electronic themotans
electronic carlasdreams
pop themotans
pop irinarimes
*/

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        sovle();
    }
    return 0;
}
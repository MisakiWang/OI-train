#include <bits/stdc++.h>
using namespace std;
const int h = 10086;
const int mod = 1e6 + 7;
const int m = 1e6 + 7;
int f[m], a[m];
int find(int x) { return f[x] == x ? x : f[x] = find(f[x]); }
int hsh(string s)
{
    int sum = 0;
    for (int i = 0; i <= s.size() - 1; i++)
        sum = (1ll * sum * h + s[i]) % mod;
    return sum;
}
int main()
{
    int sum = 0, tot = 0;
    for (string s[3]; cin >> s[1] >> s[2];)
    {
        int b[3];
        for (int i = 1; i <= 2; i++)
        {
            b[i] = hsh(s[i]);
            if (!a[b[i]]++)
                f[b[i]] = b[i], tot++;
            if (a[b[i]] & 1)
                sum++;
            else
                sum--;
        }
        if (find(b[1]) != find(b[2]))
            f[f[b[1]]] = f[b[2]], tot--;
    }
    if (tot < 2 && sum < 3)
        cout << "Possible";
    else
        cout << "Impossible";
    return 0;
}